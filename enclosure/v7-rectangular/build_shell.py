from pathlib import Path
import cadquery as cq, json
D=Path(__file__).resolve().parent
CY=87.757
ch=cq.importers.importStep(str(D.parent/'upload/internal_chassis_V4.STEP')).val().rotate((0,0,0),(1,1,1),120).translate((14.859,0,0))
def rect(w,l,z,h,r=3):
 return cq.Workplane('XY').workplane(offset=z).center(0,CY).rect(w,l).extrude(h).edges('|Z').fillet(r).val()
def cyl(x,y,z,r,h):return cq.Workplane('XY').workplane(offset=z).center(x,y).circle(r).extrude(h).val()
def box(x,y,z,a,b,c):return cq.Workplane('XY').box(a,b,c).translate((x,y,z)).val()
# +Z points into the grip. White top exterior -3.2, black floor exterior 29.3.
outer=rect(46,215,-.5,29.8)
base=outer.cut(rect(41,210,-.6,27.4,1))
lid=rect(46,215,-3.2,2.5)
active=[(0,-8.255),(0,181.864)]
mounts=[(-15.6845,70.5485),(15.6845,70.5485)]
for x,y in mounts:base=base.fuse(cyl(x,y,2.84,2.5,24))
for x,y in [(x,-8.255) for x in [-9.3,9.3]]+[(x,98.5) for x in [-10.6,10.6]]:
 base=base.fuse(cyl(x,y,2.84,1.5,24))
for x,y in active:
 base=base.fuse(cyl(x,y,2.84,6.5,14.16)).fuse(cyl(x,y,7,11,22.3))
 # Narrow locating sleeve through existing 6.35 mm hole/slot.
 # Mount position is located by the bolt through the existing chassis opening.
 lid=lid.fuse(cyl(x,y,-.7,6.5,.7)).cut(cyl(x,y,-4,2.3,8))
base=base.intersect(outer)
for x,y in active:base=base.cut(cyl(x,y,-1,2.3,34)).cut(cyl(x,y,17,9,15))
# Clear rear battery cradle wall beside the rear tower.
base=base.cut(box(0,-1.55,9.85,30,5.12,14.3))
for x,y,r in [(0,86.614,10.15),(-6.35,112.014,1.95),(0,112.014,1.95),(6.35,112.014,1.95)]:lid=lid.cut(cyl(x,y,-4,r,8))
# Side opening retained provisionally for battery switch / wiring access.
base=base.cut(box(-23,32,10.5,10,15,8))
base=base.clean();lid=lid.clean()
# Conservative depth datum is the back face of the 2.54 mm chassis plate.
envelope=cyl(0,86.614,2.54,14,22.86)
clearance_envelope=cyl(0,86.614,2.54,14,23.86)
parts={'shell_base':base,'shell_front':lid,'chassis_reference':ch,'button_envelope_reference':envelope}
report={'units':'mm','overall_mm':[46,215,32.5],'chassis':'Unmodified internal_chassis_V4.STEP, rotated +120 degrees about (1,1,1), translated X=14.859','button':{'back_face_datum_z_mm':2.54,'required_depth_mm':22.86,'provisional_diameter_mm':28,'floor_internal_z_mm':26.8,'depth_clearance_mm':1.4,'actual_body_width_and_terminals':'Not supplied; provisional envelope only'},'mounts':{'active_xy':active,'clearance_diameter_mm':4.6,'nut_access_diameter_mm':18,'nut_seat_z_mm':17,'placeholders_xy':mounts,'placeholder_chassis_hole_mm':3.81},'checks':{}}
for n,s in parts.items():
 report['checks'][n]={'valid':s.isValid(),'solids':len(s.Solids())}
 cq.exporters.export(s,str(D/(n+'.step')));cq.exporters.export(s,str(D/(n+'.stl')),tolerance=.035,angularTolerance=.08)
for a,b in [('shell_base','chassis_reference'),('shell_front','chassis_reference'),('shell_base','shell_front'),('shell_base','button_envelope_reference')]:report['checks'][a+'__'+b]=parts[a].intersect(parts[b]).Volume()
report['checks']['base__button_with_1mm_extra_depth']=base.intersect(clearance_envelope).Volume()
assy=cq.Assembly(name='FindMy_Remote_V7_Rectangular')
for n,s in parts.items():
 if n=='button_envelope_reference':continue
 assy.add(s,name=n,color=cq.Color(*({'shell_base':(.035,.035,.04),'shell_front':(.94,.94,.92),'chassis_reference':(.5,.54,.6)}[n])))
assy.save(str(D/'fit_check_assembly.step'))
(D/'fit_check.json').write_text(json.dumps(report,indent=2));print(json.dumps(report,indent=2))
