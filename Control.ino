// Upload to the separate ESP32 motor controller.
// Board: ESP32 Dev Module
// Board package: Arduino-ESP32 3.x
// Library: ESP32Servo compatible with core 3.x

#include <Arduino.h>
#include <ESP32Servo.h>
#include <cstring>
#include <cstdlib>
#include <cerrno>

// Servo connections
constexpr int PAN_PIN = 12;
constexpr int TILT_PIN = 13;

// Serial connection from ESP32-CAM
constexpr int SERIAL_RX_PIN = 4;
constexpr int SERIAL_TX_PIN = 15;
constexpr uint32_t SERIAL_BAUD = 115200;

// Stop motors if movement commands stop arriving.
constexpr uint32_t SIGNAL_TIMEOUT = 1000;

// Motor PWM settings
constexpr int PWM_FREQUENCY = 1000;
constexpr int PWM_RESOLUTION = 8;

Servo panServo;
Servo tiltServo;

struct MotorPins {
  uint8_t in1;
  uint8_t in2;
  uint8_t enable;
  uint8_t channel;
};

// Motor order:
// Front right, back right, front left, back left.
//
// Pins match your original sketch.
const MotorPins motors[] = {
  {16, 17, 22, 4},  // Front right
  {18, 19, 23, 5},  // Back right
  {26, 25, 32, 6},  // Front left
  {14, 27, 33, 7}   // Back left
};

constexpr size_t MOTOR_COUNT =
  sizeof(motors) / sizeof(motors[0]);

// Command numbers and wheel directions match the original.
//
// Each row:
// Front right, back right, front left, back left.
//
//  1 = forward
// -1 = backward
//  0 = stopped
const int8_t movementDirections[11][4] = {
  { 0,  0,  0,  0},  // 0: Stop
  { 1,  1,  1,  1},  // 1: Forward
  {-1, -1, -1, -1},  // 2: Backward
  { 1, -1, -1,  1},  // 3: Left
  {-1,  1,  1, -1},  // 4: Right
  { 1,  0,  0,  1},  // 5: Forward left
  { 0,  1,  1,  0},  // 6: Forward right
  { 0, -1, -1,  0},  // 7: Backward left
  {-1,  0,  0, -1},  // 8: Backward right
  { 1,  1, -1, -1},  // 9: Turn left
  {-1, -1,  1,  1}   // 10: Turn right
};

bool motorReady[MOTOR_COUNT] = {};
bool allMotorsReady = false;

int currentMovement = 0;
int currentSpeed = 150;

uint32_t lastMovementTime = 0;

void applyMotorOutputs() {
  for (size_t i = 0; i < MOTOR_COUNT; ++i) {
    const MotorPins &motor = motors[i];

    const int direction = allMotorsReady
      ? movementDirections[currentMovement][i]
      : 0;

    // Disable this motor before changing direction.
    if (motorReady[i]) {
      ledcWrite(motor.enable, 0);
    }

    digitalWrite(
      motor.in1,
      direction > 0 ? HIGH : LOW
    );

    digitalWrite(
      motor.in2,
      direction < 0 ? HIGH : LOW
    );

    if (motorReady[i] && direction != 0) {
      // Arduino-ESP32 3.x: write PWM using the pin.
      ledcWrite(motor.enable, currentSpeed);
    }
  }
}

void stopMotors() {
  currentMovement = 0;
  applyMotorOutputs();
}

void handleCommand(char *message) {
  // Ignore camera diagnostic messages.
  if (message[0] == '\0' || message[0] == '#') {
    return;
  }

  char *comma = strchr(message, ',');
  if (!comma) return;

  *comma = '\0';

  errno = 0;
  char *end = nullptr;
  const long value = strtol(comma + 1, &end, 10);

  // Ignore missing, malformed or overflowing values.
  if (end == comma + 1 ||
      *end != '\0' ||
      errno == ERANGE) {
    return;
  }

  if (strcmp(message, "MoveCar") == 0) {
    if (value < 0 || value > 10) {
      stopMotors();
      return;
    }

    if (!allMotorsReady && value != 0) {
      return;
    }

    const int newMovement = (int)value;
    lastMovementTime = millis();

    // Repeated commands refresh the timeout without
    // unnecessarily changing motor outputs.
    if (newMovement != currentMovement) {
      currentMovement = newMovement;
      applyMotorOutputs();

      Serial.printf(
        "MoveCar,%d\n",
        currentMovement
      );
    }
  } else if (strcmp(message, "Speed") == 0) {
    currentSpeed = (int)constrain(value, 0L, 255L);
    applyMotorOutputs();

    Serial.printf("Speed,%d\n", currentSpeed);
  } else if (strcmp(message, "Pan") == 0) {
    if (panServo.attached()) {
      panServo.write(
        (int)constrain(value, 0L, 180L)
      );
    }
  } else if (strcmp(message, "Tilt") == 0) {
    if (tiltServo.attached()) {
      tiltServo.write(
        (int)constrain(value, 0L, 180L)
      );
    }
  }
}

void readCameraCommands() {
  static char message[64];
  static size_t length = 0;
  static bool discardLine = false;

  // Bound the work so the movement timeout always runs.
  for (int n = 0;
       n < 128 && Serial1.available();
       ++n) {
    const char character = (char)Serial1.read();

    // Accept both LF and CRLF line endings.
    if (character == '\r') continue;

    if (character == '\n') {
      if (!discardLine) {
        message[length] = '\0';
        handleCommand(message);
      }

      length = 0;
      discardLine = false;
    } else if (!discardLine) {
      if (length < sizeof(message) - 1) {
        message[length++] = character;
      } else {
        // Discard an oversized line until its newline.
        length = 0;
        discardLine = true;
      }
    }
  }
}

void setup() {
  Serial.begin(SERIAL_BAUD);

  // Start with all motors disabled.
  for (size_t i = 0; i < MOTOR_COUNT; ++i) {
    pinMode(motors[i].in1, OUTPUT);
    pinMode(motors[i].in2, OUTPUT);
    pinMode(motors[i].enable, OUTPUT);

    digitalWrite(motors[i].in1, LOW);
    digitalWrite(motors[i].in2, LOW);
    digitalWrite(motors[i].enable, LOW);
  }

  // Reserve ESP32Servo's timer 0 for the servos.
  // Motor channels 4-7 are separate from its
  // channels 0, 1, 8 and 9 on the original ESP32.
  ESP32PWM::allocateTimer(0);

  panServo.setPeriodHertz(50);
  tiltServo.setPeriodHertz(50);

  panServo.attach(PAN_PIN);
  tiltServo.attach(TILT_PIN);

  if (panServo.attached()) {
    panServo.write(90);
  } else {
    Serial.println("Pan servo initialization failed");
  }

  if (tiltServo.attached()) {
    tiltServo.write(90);
  } else {
    Serial.println("Tilt servo initialization failed");
  }

  allMotorsReady = true;

  for (size_t i = 0; i < MOTOR_COUNT; ++i) {
    // Replaces ledcSetup() and ledcAttachPin().
    motorReady[i] = ledcAttachChannel(
      motors[i].enable,
      PWM_FREQUENCY,
      PWM_RESOLUTION,
      motors[i].channel
    );

    if (motorReady[i]) {
      ledcWrite(motors[i].enable, 0);
    } else {
      allMotorsReady = false;
      digitalWrite(motors[i].enable, LOW);

      Serial.printf(
        "Motor %u PWM initialization failed\n",
        (unsigned int)i
      );
    }
  }

  stopMotors();

  Serial1.begin(
    SERIAL_BAUD,
    SERIAL_8N1,
    SERIAL_RX_PIN,
    SERIAL_TX_PIN
  );

  lastMovementTime = millis();

  Serial.println(
    "Motor controller ready; "
    "receiving on GPIO4 at 115200 baud"
  );

  Serial.println(
    "Movement commands must repeat "
    "while a direction is held"
  );
}

void loop() {
  readCameraCommands();

  if (currentMovement != 0 &&
      millis() - lastMovementTime > SIGNAL_TIMEOUT) {
    stopMotors();
    Serial.println("Movement timeout: motors stopped");
  }

  delay(1);
}