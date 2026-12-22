# Enclosure

<p align="center">
  <img src="../images/enclosure-cad.jpg" width="420" alt="CAD of the assembled case">
  <img src="../images/remote-back.jpg" width="300" alt="Back of the printed remote, showing the opening for the power switch">
</p>

The electronics mount to an internal chassis, which sits between a top and bottom shell. The case is about 217 mm long and 54 mm wide at its widest point, and closes with three bolts.

## Files to print

| File | Part |
|---|---|
| [`stl/Top_Shell_STL.STL`](stl/Top_Shell_STL.STL) | Top shell, with the opening for the button and lights |
| [`stl/Bottom_Shell_STL.STL`](stl/Bottom_Shell_STL.STL) | Bottom shell, with the opening for the power switch |
| [`stl/internal_chassis_V4_STL.STL`](stl/internal_chassis_V4_STL.STL) | Chassis for the board, button, lights and batteries |

`stl/1inchbolt_STL.STL` is a bolt model for checking fit. [`step/internal_chassis_V4.STEP`](step/internal_chassis_V4.STEP) is an editable version of the chassis. All dimensions are in millimeters.

## Before printing

Boards and battery holders vary, so measure yours first. Check the mounting holes, battery pocket, button depth and wire paths. A small test print of the battery pocket and board holes is much quicker than reprinting the whole case.

## Other designs

- [`v7-rectangular/`](v7-rectangular/) is an alternative rectangular shell for the same V4 chassis, with print files, STEP models and the CadQuery source. Its [README](v7-rectangular/README.txt) lists the hardware and fit checks.
- [`archive/`](archive/) holds the earlier CAD packages as ZIP files.

These are design studies that show how the case evolved, and some use placeholder parts. Do not mix parts between versions. The scripts were written for their original folder layout, so their file paths need adjusting before they will run.
