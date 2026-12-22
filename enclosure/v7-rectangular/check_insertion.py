from pathlib import Path
import cadquery as cq,json
D=Path(__file__).resolve().parent
base=cq.importers.importStep(str(D/'shell_base.step')).val();ch=cq.importers.importStep(str(D/'chassis_reference.step')).val();lid=cq.importers.importStep(str(D/'shell_front.step')).val()
checks=[]
for h in [40,32,24,20,16,12,8,6,4,2,1,0]:
 v=base.intersect(ch.translate((0,0,-h))).Volume();checks.append({'chassis_lift_mm':h,'intersection_mm3':v})
cover=[]
for h in [20,10,5,2,1,0]:
 l=lid.translate((0,0,-h));cover.append({'cover_lift_mm':h,'base_intersection_mm3':l.intersect(base).Volume(),'chassis_intersection_mm3':l.intersect(ch).Volume()})
r=json.loads((D/'fit_check.json').read_text());r['sampled_insertion_check']=checks;r['sampled_cover_closure_check']=cover
(D/'fit_check.json').write_text(json.dumps(r,indent=2));print(json.dumps({'chassis':checks,'cover':cover},indent=2))
