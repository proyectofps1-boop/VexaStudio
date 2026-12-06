extends Reference

func _fail(message):
	printerr("VexaStudio smoke test failed: " + message)
	return false

func run(root):
	var required_classes = [
		"Terrain3D",
		"Environment3D",
		"PlayerInterface",
		"PerformanceProfile",
		"VexaDiagnostics"
	]
	for class_name in required_classes:
		if not ClassDB.class_exists(class_name):
			return _fail("Missing native class: " + class_name)

	var scene = Spatial.new()
	root.add_child(scene)
	var canvas_layer = CanvasLayer.new()
	scene.add_child(canvas_layer)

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
		return _fail("Terrain mesh was not generated from the heightmap")
	var terrain_arrays = terrain.mesh.surface_get_arrays(0)
	var terrain_vertices = terrain_arrays[Mesh.ARRAY_VERTEX]
	var terrain_indices = terrain_arrays[Mesh.ARRAY_INDEX]
	if terrain_vertices.size() != 64 or terrain_indices.size() != 294:
		return _fail("Terrain mesh did not generate the expected indexed grid")
	var maximum_height = 0.0
	for vertex in terrain_vertices:
		maximum_height = max(maximum_height, vertex.y)
	if maximum_height < 9.9:
		return _fail("Terrain mesh did not apply heightmap values")
	var initial_center_height = heightmap.get_data().get_pixel(1, 1).r
	var center_region = Rect2(1, 1, 1, 1)
	var original_center_patch = heightmap.get_data().get_rect(center_region)
	if not terrain.sculpt_height_at(Vector3(0, 0, 0), 8, 5):
		return _fail("Terrain height brush did not modify the heightmap")
	var sculpted_center_height = terrain.get_heightmap().get_data().get_pixel(1, 1).r
	var sculpted_center_patch = terrain.get_heightmap().get_data().get_rect(center_region)
	if sculpted_center_height <= initial_center_height:
		return _fail("Terrain height brush did not raise the sampled height")
	if heightmap.get_data().get_pixel(1, 1).r != initial_center_height:
		return _fail("Terrain height brush modified the shared source heightmap")
	var sculpted_vertices = terrain.mesh.surface_get_arrays(0)[Mesh.ARRAY_VERTEX]
	var mesh_height_changed = false
	for i in range(terrain_vertices.size()):
		if abs(sculpted_vertices[i].y - terrain_vertices[i].y) > 0.001:
			mesh_height_changed = true
			break
	if not mesh_height_changed:
		return _fail("Terrain mesh did not update after sculpting")
	if not terrain.set_heightmap_region(original_center_patch, Vector2(1, 1)):
		return _fail("Terrain brush undo did not restore the heightmap region")
	if terrain.get_heightmap().get_data().get_pixel(1, 1).r != initial_center_height:
		return _fail("Terrain brush undo did not restore the original height")
	if not terrain.set_heightmap_region(sculpted_center_patch, Vector2(1, 1)):
		return _fail("Terrain brush redo did not restore the sculpted region")
	if terrain.get_heightmap().get_data().get_pixel(1, 1).r != sculpted_center_height:
		return _fail("Terrain brush redo did not restore the sculpted height")
	if not terrain.sculpt_height_at(Vector3(0, 0, 0), 8, -1000):
		return _fail("Terrain height brush did not lower the heightmap")
	if terrain.get_heightmap().get_data().get_pixel(1, 1).r > 0.001:
		return _fail("Terrain height brush did not clamp the heightmap lower bound")
	if terrain.sculpt_height_at(Vector3(0, 0, 0), 8, -1000):
		return _fail("Terrain height brush changed pixels below the heightmap lower bound")
	var terrain_collision = terrain.get_node("TerrainCollision/CollisionShape")
	if terrain_collision.shape == null or terrain_collision.disabled:
		return _fail("Terrain collision shape was not generated")

	var sun = DirectionalLight.new()
	sun.name = "Sun"
	scene.add_child(sun)
	var environment = Environment3D.new()
	scene.add_child(environment)
	environment.sun_light_path = NodePath("../Sun")
	environment.time_of_day = 12.0
	environment.fog_enabled = true
	if environment.get_environment().ambient_light_energy < 0.9:
		return _fail("Environment did not apply daytime lighting")
	if not environment.get_environment().is_fog_enabled():
		return _fail("Environment did not enable fog")
	if sun.get_param(Light.PARAM_ENERGY) < 0.9:
		return _fail("Environment did not control its assigned sun")

	var interface = PlayerInterface.new()
	interface.max_health = 150
	interface.health = 75
	interface.max_stamina = 120
	interface.stamina = 60
	interface.ammunition = 12
	canvas_layer.add_child(interface)
	if interface.health != 75 or interface.stamina != 60 or interface.ammunition != 12:
		return _fail("PlayerInterface did not retain updated player values")
	if interface.get_node("HealthLabel").text != "Vida: 75 / 150":
		return _fail("PlayerInterface did not update the health display")
	if interface.get_node("StaminaLabel").text != "Energia: 60 / 120":
		return _fail("PlayerInterface did not update the stamina display")
	var ammunition_text = interface.get_node("AmmunitionLabel").text
	if ammunition_text.find("Munici") != 0 or ammunition_text.find("12") < 0:
		return _fail("PlayerInterface did not update the ammunition display: " + ammunition_text)
	interface.health = 200
	interface.stamina = -1
	if interface.health != 150 or interface.stamina != 0:
		return _fail("PlayerInterface did not clamp health and stamina to valid ranges")
	interface.health = 75
	interface.stamina = 60

	var original_target_fps = Engine.get_target_fps()
	var performance_profile = PerformanceProfile.new()
	performance_profile.profile = PerformanceProfile.PROFILE_POWER_SAVING
	scene.add_child(performance_profile)
	if Engine.get_target_fps() != 30:
		return _fail("Power-saving profile did not cap FPS at 30")
	performance_profile.profile = PerformanceProfile.PROFILE_UNCAPPED
	if Engine.get_target_fps() != 0:
		return _fail("Uncapped profile did not remove the FPS limit")
	performance_profile.free()
	if Engine.get_target_fps() != original_target_fps:
		return _fail("Performance profile did not restore the previous FPS limit")

	var diagnostics = VexaDiagnostics.new()
	diagnostics.enabled = true
	canvas_layer.add_child(diagnostics)
	if not diagnostics.visible:
		return _fail("Diagnostics overlay did not become visible")

	var saved_scene_root = Node.new()
	saved_scene_root.name = "VexaStudioSmokeScene"
	var saved_canvas_layer = CanvasLayer.new()
	saved_canvas_layer.name = "HUD"
	saved_scene_root.add_child(saved_canvas_layer)
	saved_canvas_layer.owner = saved_scene_root
	var saved_child = Spatial.new()
	saved_child.name = "SavedNode"
	saved_scene_root.add_child(saved_child)
	saved_child.owner = saved_scene_root
	var saved_terrain = Terrain3D.new()
	saved_terrain.name = "SavedTerrain"
	saved_terrain.resolution = 8
	saved_terrain.heightmap = heightmap
	if not saved_terrain.sculpt_height_at(Vector3(0, 0, 0), 8, 3):
		return _fail("Could not sculpt the terrain saved in the smoke scene")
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
	saved_canvas_layer.add_child(saved_interface)
	saved_interface.owner = saved_scene_root
	var saved_profile = PerformanceProfile.new()
	saved_profile.name = "SavedPerformanceProfile"
	saved_profile.profile = PerformanceProfile.PROFILE_POWER_SAVING
	saved_scene_root.add_child(saved_profile)
	saved_profile.owner = saved_scene_root
	var saved_diagnostics = VexaDiagnostics.new()
	saved_diagnostics.name = "SavedDiagnostics"
	saved_canvas_layer.add_child(saved_diagnostics)
	saved_diagnostics.owner = saved_scene_root
	var packed_scene = PackedScene.new()
	if packed_scene.pack(saved_scene_root) != OK:
		return _fail("Could not pack a scene for saving")
	var save_path = "res://VexaStudioSmokeScene.tscn"
	if ResourceSaver.save(save_path, packed_scene) != OK:
		return _fail("Could not save a scene")
	var reopened_scene = ResourceLoader.load(save_path)
	if reopened_scene == null:
		return _fail("Could not reopen the saved scene")

	root.remove_child(scene)
	scene.free()
	var reopened_instance = reopened_scene.instance()
	if reopened_instance == null:
		return _fail("Could not instantiate the saved scene")
	if reopened_instance.get_node("SavedTerrain").resolution != 8:
		return _fail("Saved Terrain3D settings did not survive scene reload")
	var reopened_heightmap = reopened_instance.get_node("SavedTerrain").get_heightmap()
	if reopened_heightmap == null or reopened_heightmap.get_data().get_pixel(1, 1).r <= initial_center_height:
		return _fail("Terrain brush changes did not survive scene save and reload")
	if reopened_instance.get_node("SavedEnvironment").time_of_day != 18.0:
		return _fail("Saved Environment3D settings did not survive scene reload")
	if reopened_instance.get_node("HUD/SavedPlayerInterface").health != 42:
		return _fail("Saved PlayerInterface settings did not survive scene reload")
	if reopened_instance.get_node("SavedPerformanceProfile").profile != PerformanceProfile.PROFILE_POWER_SAVING:
		return _fail("Saved performance profile did not survive scene reload")
	if reopened_instance.get_node("HUD/SavedDiagnostics").enabled:
		return _fail("Saved diagnostics settings did not survive scene reload")
	reopened_instance.free()
	saved_scene_root.free()
	return true
