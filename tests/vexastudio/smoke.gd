extends SceneTree

func _fail(message):
	printerr("VexaStudio smoke test failed: " + message)
	quit(1)

func _contains_mesh(node):
	if node is MeshInstance:
		return true
	for child in node.get_children():
		if _contains_mesh(child):
			return true
	return false

func _init():
	var required_classes = [
		"Terrain3D",
		"Environment3D",
		"PlayerInterface",
		"PerformanceProfile",
		"VexaDiagnostics"
	]
	for class_name in required_classes:
		if not ClassDB.class_exists(class_name):
			_fail("Missing native class: " + class_name)
			return

	var blender_scene = ResourceLoader.load("res://blender_cube.glb")
	if blender_scene == null:
		_fail("Could not load the scene exported by Blender 3.0")
		return
	if not (blender_scene is PackedScene):
		_fail("Blender 3.0 GLB was not imported as a PackedScene")
		return
	var blender_instance = blender_scene.instance()
	if blender_instance == null:
		_fail("Blender 3.0 scene could not be instantiated")
		return
	if not _contains_mesh(blender_instance):
		_fail("Blender 3.0 scene did not import its mesh node")
		return
	blender_instance.free()

	var scene = Spatial.new()
	root.add_child(scene)

	var image = Image.new()
	image.create(4, 4, false, Image.FORMAT_RGBA8)
	image.lock()
	for y in range(4):
		for x in range(4):
			var height = float(x + y) / 6.0
			image.set_pixel(x, y, Color(height, height, height, 1.0))
	image.unlock()

	var heightmap = ImageTexture.new()
	heightmap.create_from_image(image)

	var terrain = Terrain3D.new()
	terrain.resolution = 8
	terrain.terrain_size = Vector2(16, 16)
	terrain.height_scale = 10
	terrain.heightmap = heightmap
	terrain.collision_enabled = true
	scene.add_child(terrain)
	if terrain.mesh == null or terrain.mesh.get_surface_count() != 1:
		_fail("Terrain mesh was not generated from the heightmap")
		return
	var terrain_vertices = terrain.mesh.surface_get_arrays(0)[Mesh.ARRAY_VERTEX]
	if terrain_vertices.size() != 294:
		_fail("Terrain mesh did not use the requested grid resolution")
		return
	var maximum_height = 0.0
	for vertex in terrain_vertices:
		maximum_height = max(maximum_height, vertex.y)
	if maximum_height < 9.9:
		_fail("Terrain mesh did not apply heightmap values")
		return
	var terrain_collision = terrain.get_node("TerrainCollision/CollisionShape")
	if terrain_collision.shape == null or terrain_collision.disabled:
		_fail("Terrain collision shape was not generated")
		return

	var sun = DirectionalLight.new()
	sun.name = "Sun"
	scene.add_child(sun)
	var environment = Environment3D.new()
	scene.add_child(environment)
	environment.sun_light_path = NodePath("../Sun")
	environment.time_of_day = 12.0
	environment.fog_enabled = true
	if environment.get_environment().ambient_light_energy < 0.9:
		_fail("Environment did not apply daytime lighting")
		return
	if not environment.get_environment().is_fog_enabled():
		_fail("Environment did not enable fog")
		return
	if sun.get_param(Light.PARAM_ENERGY) < 0.9:
		_fail("Environment did not control its assigned sun")
		return

	var interface = PlayerInterface.new()
	interface.max_health = 150
	interface.health = 75
	interface.max_stamina = 120
	interface.stamina = 60
	interface.ammunition = 12
	scene.add_child(interface)
	if interface.health != 75 or interface.stamina != 60 or interface.ammunition != 12:
		_fail("PlayerInterface did not retain updated player values")
		return

	var original_target_fps = Engine.get_target_fps()
	var performance_profile = PerformanceProfile.new()
	performance_profile.profile = PerformanceProfile.PROFILE_POWER_SAVING
	scene.add_child(performance_profile)
	if Engine.get_target_fps() != 30:
		_fail("Power-saving profile did not cap FPS at 30")
		return
	performance_profile.profile = PerformanceProfile.PROFILE_UNCAPPED
	if Engine.get_target_fps() != 0:
		_fail("Uncapped profile did not remove the FPS limit")
		return
	performance_profile.free()
	if Engine.get_target_fps() != original_target_fps:
		_fail("Performance profile did not restore the previous FPS limit")
		return

	var diagnostics = VexaDiagnostics.new()
	diagnostics.enabled = true
	scene.add_child(diagnostics)
	if not diagnostics.visible:
		_fail("Diagnostics overlay did not become visible")
		return

	var saved_scene_root = Node.new()
	saved_scene_root.name = "VexaStudioSmokeScene"
	var saved_child = Spatial.new()
	saved_child.name = "SavedNode"
	saved_scene_root.add_child(saved_child)
	saved_child.owner = saved_scene_root
	var saved_terrain = Terrain3D.new()
	saved_terrain.name = "SavedTerrain"
	saved_terrain.resolution = 8
	saved_scene_root.add_child(saved_terrain)
	saved_terrain.owner = saved_scene_root
	var saved_environment = Environment3D.new()
	saved_environment.name = "SavedEnvironment"
	saved_environment.time_of_day = 18.0
	saved_scene_root.add_child(saved_environment)
	saved_environment.owner = saved_scene_root
	var saved_interface = PlayerInterface.new()
	saved_interface.name = "SavedPlayerInterface"
	saved_interface.health = 42
	saved_scene_root.add_child(saved_interface)
	saved_interface.owner = saved_scene_root
	var saved_profile = PerformanceProfile.new()
	saved_profile.name = "SavedPerformanceProfile"
	saved_profile.profile = PerformanceProfile.PROFILE_POWER_SAVING
	saved_scene_root.add_child(saved_profile)
	saved_profile.owner = saved_scene_root
	var saved_diagnostics = VexaDiagnostics.new()
	saved_diagnostics.name = "SavedDiagnostics"
	saved_scene_root.add_child(saved_diagnostics)
	saved_diagnostics.owner = saved_scene_root
	var packed_scene = PackedScene.new()
	if packed_scene.pack(saved_scene_root) != OK:
		_fail("Could not pack a scene for saving")
		return
	var save_path = "res://VexaStudioSmokeScene.tscn"
	if ResourceSaver.save(save_path, packed_scene) != OK:
		_fail("Could not save a scene")
		return
	var reopened_scene = ResourceLoader.load(save_path)
	if reopened_scene == null:
		_fail("Could not reopen the saved scene")
		return
	var reopened_instance = reopened_scene.instance()
	if reopened_instance == null:
		_fail("Could not instantiate the saved scene")
		return
	if reopened_instance.get_node("SavedTerrain").resolution != 8:
		_fail("Saved Terrain3D settings did not survive scene reload")
		return
	if reopened_instance.get_node("SavedEnvironment").time_of_day != 18.0:
		_fail("Saved Environment3D settings did not survive scene reload")
		return
	if reopened_instance.get_node("SavedPlayerInterface").health != 42:
		_fail("Saved PlayerInterface settings did not survive scene reload")
		return
	if reopened_instance.get_node("SavedPerformanceProfile").profile != PerformanceProfile.PROFILE_POWER_SAVING:
		_fail("Saved performance profile did not survive scene reload")
		return
	if reopened_instance.get_node("SavedDiagnostics").enabled:
		_fail("Saved diagnostics settings did not survive scene reload")
		return
	reopened_instance.free()

	var result_file = File.new()
	if result_file.open("res://smoke_result.txt", File.WRITE) != OK:
		_fail("Could not write the smoke-test result")
		return
	result_file.store_line("VEXASTUDIO_SMOKE_OK")
	result_file.close()
	quit()
