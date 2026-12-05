import os
import sys

import bpy


arguments = sys.argv[sys.argv.index("--") + 1:]
if len(arguments) != 1:
    raise RuntimeError("Expected the output GLB path after --")

output_path = os.path.abspath(arguments[0])
bpy.ops.object.select_all(action="SELECT")
bpy.ops.object.delete(use_global=False)
bpy.ops.preferences.addon_enable(module="io_scene_gltf2")
bpy.ops.mesh.primitive_cube_add(size=2.0, location=(0.0, 0.0, 1.0))
bpy.context.active_object.name = "VexaStudioBlenderCube"
bpy.ops.export_scene.gltf(filepath=output_path, export_format="GLB", use_selection=True)

if not os.path.isfile(output_path) or os.path.getsize(output_path) < 20:
    raise RuntimeError("Blender did not produce the expected GLB file")
