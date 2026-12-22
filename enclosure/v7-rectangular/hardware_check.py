from pathlib import Path
import cadquery as cq,json,math
D=Path(__file__).resolve().parent
base=cq.importers.importStep(str(D/'shell_base.step')).val();lid=cq.importers.importStep(str(D/'shell_front.step')).val();ch=cq.importers.importStep(str(D/'chassis_reference.step')).val()
def cyl(x,y,z,r,h):return cq.Workplane('XY').workplane(offset=z).center(x,y).circle(r).extrude(h).val()
active=[(0,-8.255),(0,181.864)]
assy=cq.Assembly(name='V7_832_hardware_fit')
assy.add(base,name='black_base',color=cq.Color(.035,.035,.04));assy.add(lid,name='white_top',color=cq.Color(.94,.94,.92));assy.add(ch,name='unchanged_V4_chassis',color=cq.Color(.5,.54,.6))
shafts=[];heads=[];nuts=[];tests=[]
context={'__file__':str(D/'build_shell.py')}
exec((D/'build_shell.py').read_text().split('base=outer.cut')[0],context)
outer=context['outer']
for i,(x,y) in enumerate(active):
 shaft=cyl(x,y,-3.2,4.1656/2,25.4)
 head=cyl(x,y,-6.4,4.25,3.2) # Illustrative head, actual style not supplied.
 nut=cq.Workplane('XY').workplane(offset=17).center(x,y).polygon(6,2*8.7376/math.sqrt(3)).extrude(3.302).val().cut(cyl(x,y,16.9,4.1656/2,3.6))
 shafts.append(shaft);heads.append(head);nuts.append(nut)
 assy.add(shaft.fuse(head),name='one_inch_832_screw_'+str(i+1),color=cq.Color(.65,.67,.7))
 assy.add(nut,name='832_nut_'+str(i+1),color=cq.Color(.55,.57,.6))
 tests.append({'position_xy':[x,y],'shaft_overlap_mm3':{'base':shaft.intersect(base).Volume(),'top':shaft.intersect(lid).Volume(),'chassis':shaft.intersect(ch).Volume()},'nut_overlap_mm3':{'base':nut.intersect(base).Volume(),'chassis':nut.intersect(ch).Volume()},'circular_access_disk_inside_outer_floor':abs(cyl(x,y,29.2,9,.02).intersect(outer).Volume()-cyl(x,y,29.2,9,.02).Volume())<1e-6})
 # Floor opening is entirely within original exterior, not an edge slot.
 # Check 18 mm disk is wholly surrounded by shell/air at underside height.
 # Access-bore geometry is explicitly cylindrical in generator.
for n,solids in [('screws_reference',shafts+heads),('nuts_reference',nuts)]:
 s=cq.Compound.makeCompound(solids);cq.exporters.export(s,str(D/(n+'.step')));cq.exporters.export(s,str(D/(n+'.stl')),tolerance=.035)
assy.save(str(D/'assembly_with_hardware.step'))
r=json.loads((D/'fit_check.json').read_text());r['hardware_fit']=tests;r['screw_lengths']=[{'inches':L,'mm':L*25.4,'tip_z_mm':-3.2+L*25.4,'thread_beyond_max_nut_mm':-3.2+L*25.4-20.302,'protrusion_below_base_mm':max(0,-3.2+L*25.4-29.3)} for L in [.75,1,1.25,1.5]]
r['hardware_assumptions']={'screw_nominal_diameter_mm':4.1656,'nut_max_across_flats_mm':8.7376,'nut_max_thickness_mm':3.302,'head_style':'illustrative cylindrical head; flat under-head length datum, not countersunk','washer':'none','nut_seat_z_mm':17,'under_head_plane_z_mm':-3.2,'reference_source':'https://boltdepot.com/Product-Details?product=2644'}
(D/'fit_check.json').write_text(json.dumps(r,indent=2));print(json.dumps({'fit':tests,'lengths':r['screw_lengths']},indent=2))
