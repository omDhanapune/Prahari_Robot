// PRAHARI Smart Medicine Delivery Robot - editable parametric concept CAD
// Units: millimeters. This is a visual/fit-planning model, not a manufacturing-certified assembly.
$fn = 20;

// Main dimensions based on the supplied reference image and prior chassis dimensions
plate_x = 240;
plate_y = 240;
plate_t = 5;
rod_d = 10;
rod_h = 50;
wheel_d = 68;
wheel_w = 26;

// -------- reusable components --------
module rounded_plate(x=plate_x, y=plate_y, t=plate_t, r=5, hole_d=5, hole_offset=18, rod_holes=true) {
    difference() {
        cube([x,y,t], center=true);
        // Four corner mounting holes
        for (sx=[-1,1], sy=[-1,1])
            translate([sx*(x/2-hole_offset), sy*(y/2-hole_offset), 0])
                cylinder(d=hole_d, h=t+1, center=true);
        // Six rod holes: two rows, three columns
        if (rod_holes)
            for (xx=[-75,0,75], yy=[-82,82])
                translate([xx,yy,0]) cylinder(d=rod_d+1, h=t+1, center=true);
        // central cable/weight-relief opening
        cube([70,45,t+1], center=true);
    }
}

module upper_quadrant_plate(x=117, y=117, t=4) {
    difference() {
        cube([x,y,t],center=true);
        for (sx=[-1,1], sy=[-1,1])
            translate([sx*(x/2-10), sy*(y/2-10), 0]) cylinder(d=4.5,h=t+1,center=true);
    }
}

module rod() { cylinder(d=rod_d, h=rod_h); }

// Simplified rugged wheel with a yellow hub, axle along Y.
module wheel() {
    rotate([90,0,0]) {
        difference() {
            cylinder(d=wheel_d, h=wheel_w, center=true);
            cylinder(d=22, h=wheel_w+1, center=true);
        }
        // Yellow hub disk and five spokes are stylized for visual identification.
        color([0.98,0.68,0.02]) cylinder(d=42, h=wheel_w+0.6, center=true);
        color([0.98,0.76,0.06]) {
            for (a=[0:72:288]) rotate([0,0,a]) translate([0,0,0]) cube([7,28,wheel_w+1],center=true);
        }
        color([0.12,0.14,0.17]) cylinder(d=17, h=wheel_w+1.5, center=true);
    }
}

module dc_motor() {
    color([0.58,0.62,0.66]) rotate([90,0,0]) cylinder(d=28,h=38,center=true);
    color([0.72,0.75,0.78]) rotate([90,0,0]) translate([0,0,20]) cylinder(d=8,h=12,center=true);
}

module l298n_board() {
    color([0.04,0.43,0.20]) cube([52,42,3],center=true);
    color([0.12,0.14,0.16]) translate([0,0,4]) cube([22,20,5],center=true);
    color([0.65,0.68,0.7]) translate([0,0,7]) cube([26,7,7],center=true);
    for (x=[-20,20],y=[-14,14]) color([0.08,0.15,0.18]) translate([x,y,3]) cube([5,5,4],center=true);
}

module battery_pack() {
    for (i=[0:5]) {
        color([0.48,0.19,0.68])
            translate([i%3*22-22, floor(i/3)*22-11, 0])
                rotate([90,0,0]) cylinder(d=18,h=64,center=true);
        color([0.78,0.77,0.82])
            translate([i%3*22-22, floor(i/3)*22-11, 32]) sphere(d=2.5);
    }
}

module medicine_box() {
    color([0.78,0.86,0.92,0.78]) translate([0,0,0]) cube([142,105,62],center=true);
    color([0.88,0.92,0.95,0.9]) translate([0,0,32]) cube([146,109,4],center=true);
    color([0.9,0.05,0.06]) translate([0,0,34.5]) union() {
        cube([12,3,1],center=true);
        cube([3,12,1],center=true);
    }
}

module pan_tilt_camera() {
    color([0.08,0.09,0.11]) translate([0,0,13]) cube([28,28,26],center=true);
    color([0.08,0.09,0.11]) translate([0,0,31]) cube([38,28,10],center=true);
    color([0.12,0.14,0.16]) translate([0,0,47]) cube([35,25,24],center=true);
    color([0.02,0.03,0.04]) translate([0,0,47]) rotate([90,0,0]) cylinder(d=17,h=26,center=true);
    color([0.2,0.23,0.26]) translate([0,0,47]) rotate([90,0,0]) cylinder(d=10,h=27,center=true);
}

module ultrasonic_sensor() {
    color([0.04,0.30,0.68]) cube([48,15,24],center=true);
    for (x=[-13,13]) {
        color([0.68,0.72,0.76]) translate([x,0,1]) rotate([90,0,0]) cylinder(d=17,h=16,center=true);
        color([0.09,0.12,0.16]) translate([x,0,1]) rotate([90,0,0]) cylinder(d=13,h=16.5,center=true);
    }
}

// -------- chassis assembly --------
module robot() {
    // Four wheels and four motors: left/right at front and rear.
    for (x=[-95,95], y=[-90,90]) {
        translate([x, y*1.28, 39]) wheel();
        translate([x, y*1.02, 39]) dc_motor();
    }

    // Two motor-support plates mounted below the lower base plate.
    for (sy=[-1,1])
        color([0.10,0.12,0.14])
            translate([0,sy*86,27]) cube([240,75,5],center=true);

    // Two base plates, separated by six 50 mm rods.
    color([0.09,0.11,0.13]) translate([0,0,45]) rounded_plate();
    for (xx=[-75,0,75], yy=[-82,82])
        color([0.68,0.53,0.27]) translate([xx,yy,50]) rod();
    color([0.09,0.11,0.13]) translate([0,0,100]) rounded_plate();

    // Four upper plates, arranged as a segmented upper deck.
    for (sx=[-1,1], sy=[-1,1])
        color([0.12,0.14,0.16])
            translate([sx*59,sy*59,104.5]) upper_quadrant_plate();

    // Electronics and power pack between the base plates.
    translate([-68,-12,74]) l298n_board();
    translate([68,-12,74]) l298n_board();
    translate([0,25,77]) battery_pack();
    color([0.05,0.20,0.48]) translate([0,-57,75]) cube([42,28,5],center=true); // ESP32 board
    color([0.05,0.20,0.48]) translate([53,54,75]) cube([35,25,5],center=true); // buck converter

    // Medicine box and camera/sensor assembly on the upper deck.
    translate([0,0,138]) medicine_box();
    translate([0,103,121]) pan_tilt_camera();
    translate([0,-119,117]) ultrasonic_sensor();
}

robot();
