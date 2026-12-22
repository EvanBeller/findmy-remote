import bpy, math
from mathutils import Vector
from pathlib import Path
D=Path('/workspace/scratch/0d66efacc179/design_v7')
bpy.ops.object.select_all(action='SELECT');bpy.ops.object.delete(use_global=False)
scene=bpy.context.scene;scene.render.engine='CYCLES';scene.cycles.samples=24;scene.cycles.use_denoising=False
scene.render.resolution_x=1100;scene.render.resolution_y=750;scene.render.resolution_percentage=100
scene.world.color=(.7,.7,.7)
for name,col in [('shell_base',(.018,.018,.021,1)),('shell_front',(.9,.9,.88,1)),('chassis_reference',(.35,.4,.46,1)),('screws_reference',(.5,.52,.55,1)),('nuts_reference',(.5,.52,.55,1))]:
 bpy.ops.wm.stl_import(filepath=str(D/(name+'.stl')));o=bpy.context.object;o.name=name
 mat=bpy.data.materials.new(name);mat.diffuse_color=col;mat.use_nodes=True;bs=mat.node_tree.nodes.get('Principled BSDF');bs.inputs['Base Color'].default_value=col;bs.inputs['Roughness'].default_value=.3;o.data.materials.append(mat)
 for p in o.data.polygons:p.use_smooth=True
 mod=o.modifiers.new('Split sharp edges','EDGE_SPLIT');mod.split_angle=.2;mod.use_edge_angle=True
# Area lights aimed into the front (negative Z).
for pos,power,size in [((0,20,-170),1000000,140),((140,70,-70),700000,110),((-100,-50,60),1000000,100),((0,87,200),800000,140)]:
 bpy.ops.object.light_add(type='AREA',location=pos);o=bpy.context.object;o.data.energy=power;o.data.shape='DISK';o.data.size=size;o.rotation_euler=(Vector((0,87.757,10))-o.location).to_track_quat('-Z','Y').to_euler()
bpy.ops.object.camera_add();cam=bpy.context.object;scene.camera=cam;cam.data.type='ORTHO';cam.data.ortho_scale=265
for name,pos,show in [('perspective',(180,260,-220),True),('side',(330,87.757,4),True),('inside',(180,260,-220),False),('bottom',(0,87.757,350),True)]:
 bpy.data.objects['shell_front'].hide_render=not show;bpy.data.objects['chassis_reference'].hide_render=show
 bpy.data.objects['screws_reference'].hide_render=not show;bpy.data.objects['nuts_reference'].hide_render=not show
 cam.location=pos;direction=Vector((0,87.757,10))-cam.location;cam.rotation_euler=direction.to_track_quat('-Z','Y').to_euler();cam.rotation_euler.rotate_axis('Z',math.pi)
 if name=='bottom':cam.rotation_euler.rotate_axis('Z',math.pi/2)
 scene.render.filepath=str(D/(name+'.png'));bpy.ops.render.render(write_still=True)
