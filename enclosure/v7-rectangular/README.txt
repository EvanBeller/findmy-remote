FindMy Remote V7 — simple rectangular shell

White lid, black base. 46 x 215 x 32.5 mm (1.28 inches thick).
3 mm plan corner radii; straight seam with 0.2 mm assembly clearance.

Your existing V4 chassis is UNCHANGED. Do not reprint it for this shell.
PRINT_white_lid.stl and PRINT_black_base.stl are oriented on the bed.
Other STLs and STEP files use the common assembly coordinates.
Print only the two PRINT files; chassis and button envelope are references.
Use normal dimensional accuracy settings; inspect the nut-seat bridges in the slicer and use removable support if needed.

Hardware: two #8-32 x 1 inch screws, plain hex nuts, no washers in the modeled stack.
4.6 mm shell clearance holes; 18 mm circular underside plier access.
1 inch gives approximately 1.90 mm thread beyond a 3.302 mm nut.
3/4 inch is too short. 1-1/4 inch fits below the floor but offers less plier space; 1 inch preferred.
1-1/2 inch protrudes approximately 5.6 mm. Screw head geometry is illustrative.
Existing 3.81 mm shoulder holes remain unused placeholders; do not force #8 screws through them.

Button depth reserved: 22.86 mm (0.9 inch) measured conservatively from BACK of chassis plate, plus 1.4 mm to inside floor.
Button width is provisional: 28 mm diameter keep-out. Confirm actual body, nut, terminals and wire bends.
Button cover aperture: 20.3 mm; LED apertures: 3.9 mm.
Side opening retained provisionally for battery switch / wiring; check actual electronics positions.

Checks: valid single-solid shell halves; no overlap with unmodified chassis or each other; no overlap with provisional button depth envelope, including 1 mm extra depth.
Sampled vertical chassis insertion and lid closure passed; screw shafts and modeled plain nuts clear both shell and chassis.
Electronics, button width/terminals, plier access, print tolerance and durability still require physical testing.

Assembly: place chassis into black base, align rear slot and tip hole with towers, fit white lid, insert two screws from top and hold nuts through bottom holes.
Small shoulder and button-area support posts have nominal 0.3 mm axial clearance to chassis.

Source: build_shell.py, hardware_check.py, check_insertion.py. Requires CadQuery 2.7.
Original supplied chassis STEP included for reference.
