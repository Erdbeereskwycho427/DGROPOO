import bpy, json
import math
from pathlib import Path
from mathutils import Vector
H=Path(__file__).parent
P=Path(__file__).resolve().parents[2]
bpy.ops.wm.read_factory_settings(use_empty=True)
bpy.ops.import_scene.fbx(filepath=str(P/'ANiM zombis.fbx'))
arm=next(o for o in bpy.context.scene.objects if o.type=='ARMATURE')
dummy=next(o for o in bpy.context.scene.objects if o.type=='MESH')
action=arm.animation_data.action
arm.animation_data.action=None
arm.data.pose_position='REST'
bpy.context.view_layer.update()
def bounds(obj):
    pts=[obj.matrix_world@Vector(v) for v in obj.bound_box]
    return Vector([min(v[i] for v in pts) for i in range(3)]),Vector([max(v[i] for v in pts) for i in range(3)])
dl,dh=bounds(dummy)
bpy.ops.import_scene.gltf(filepath=str(P/'models/mojo/zombie_creature_infected.glb'))
zombies=[o for o in bpy.context.selected_objects if o.type=='MESH']
for obj in zombies:
    zl,zh=bounds(obj)
    print('ALIGN',obj.name,list(zl),list(zh),'TO',list(dl),list(dh),flush=True)
    s=(dh.z-dl.z)/(zh.z-zl.z)
    sx=(dh.x-dl.x)/(zh.x-zl.x)
    # Bake world-space vertices: the engine does not apply mesh-node transforms.
    for v in obj.data.vertices:
        q=obj.matrix_world@v.co
        v.co=Vector(((q.x-(zl.x+zh.x)/2)*sx,(q.y-(zl.y+zh.y)/2)*s,(q.z-zl.z)*s+dl.z))
    obj.parent=None;obj.matrix_world.identity()
    # Match the downloaded A-pose to the donor's T-pose before skin transfer.
    for v in obj.data.vertices:
        x,y,z=v.co
        if abs(x)>.22 and z>.82:
            side=1 if x>0 else -1
            dx=abs(x)-.22;dz=z-1.43
            angle=math.radians(35)
            nx=.22+.72*(dx*math.cos(angle)-dz*math.sin(angle))
            nz=1.43+.72*(dx*math.sin(angle)+dz*math.cos(angle))
            blend=min(1,max(0,(abs(x)-.22)/.13))
            v.co.x=x*(1-blend)+side*nx*blend
            v.co.z=z*(1-blend)+nz*blend
    bpy.ops.object.select_all(action='DESELECT')
    obj.select_set(True);arm.select_set(True);bpy.context.view_layer.objects.active=arm
    # Transfer the donor's existing skin weights by nearby surface vertices.
    # Bone heat fails on this disconnected downloaded mesh.
    from mathutils.kdtree import KDTree
    tree=KDTree(len(dummy.data.vertices))
    for v in dummy.data.vertices:tree.insert(dummy.matrix_world@v.co,v.index)
    tree.balance()
    for group in dummy.vertex_groups:obj.vertex_groups.new(name=group.name)
    for v in obj.data.vertices:
        weights={};samples=tree.find_n(v.co,4)
        total=sum(1/(dist+.00001)**2 for co,index,dist in samples)
        for co,index,dist in samples:
            factor=1/(dist+.00001)**2/total
            for g in dummy.data.vertices[index].groups:
                weights[g.group]=weights.get(g.group,0)+g.weight*factor
        best=sorted(weights.items(),key=lambda p:p[1],reverse=True)[:4]
        norm=sum(w for idx,w in best)
        for idx,w in best:obj.vertex_groups[idx].add([v.index],w/norm,'REPLACE')
    modifier=obj.modifiers.new('Esqueleto zombi','ARMATURE');modifier.object=arm
    bpy.context.view_layer.objects.active=obj;arm.select_set(False)
    bpy.ops.object.vertex_group_limit_total(limit=4)
    bpy.ops.object.vertex_group_normalize_all(lock_active=False)
    missing=sum(1 for v in obj.data.vertices if sum(g.weight for g in v.groups)<0.01)
    print('WEIGHTS',len(obj.data.vertices),'missing',missing,flush=True)
    if missing: raise RuntimeError('Vertices sin pesos')
bpy.data.objects.remove(dummy,do_unlink=True)
arm.data.pose_position='POSE'
# One source action, three named NLA strips. glTF trims each strip to its range.
arm.animation_data.action=None
for name,start,end in [('Caminar',1,48),('Atacar',49,96),('Morir',97,168)]:
    track=arm.animation_data.nla_tracks.new();track.name=name
    strip=track.strips.new(name,1,action)
    strip.action_frame_start=start;strip.action_frame_end=end
    strip.frame_start=1;strip.frame_end=end-start+1
    strip.extrapolation='NOTHING'
bpy.ops.object.select_all(action='DESELECT')
arm.select_set(True)
for obj in zombies:obj.select_set(True)
bpy.context.view_layer.objects.active=arm
scene=bpy.context.scene;scene.frame_start=1;scene.frame_end=168;scene.frame_set(1)
props=bpy.ops.export_scene.gltf.get_rna_type().properties
print('EXPORT_MODES',[(x.identifier,x.name) for x in props['export_animation_mode'].enum_items],flush=True)
bpy.ops.export_scene.gltf(filepath=str(H/'zombi_animado.glb'),export_format='GLB',use_selection=True,export_animations=True,export_animation_mode='NLA_TRACKS',export_force_sampling=True,export_frame_range=False,export_yup=True,export_apply=False)
bpy.ops.wm.save_as_mainfile(filepath=str(H/'zombi_preparado.blend'))
print('DONE',flush=True)
