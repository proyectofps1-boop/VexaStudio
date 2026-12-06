# Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT
tool
extends EditorPlugin

var _brush_button
var _radius_label
var _radius
var _strength_label
var _strength
var _terrain = null
var _brush_active = false

func _enter_tree():
	set_input_event_forwarding_always_enabled()
	_brush_button = ToolButton.new()
	_brush_button.text = "Esculpir terreno"
	_brush_button.toggle_mode = true
	_brush_button.hint_tooltip = "Activa el pincel Terrain3D; clic izquierdo eleva o baja el terreno."
	_brush_button.connect("toggled", self, "_on_brush_toggled")
	add_control_to_container(CONTAINER_SPATIAL_EDITOR_MENU, _brush_button)

	_radius_label = Label.new()
	_radius_label.text = "Radio"
	add_control_to_container(CONTAINER_SPATIAL_EDITOR_MENU, _radius_label)
	_radius = SpinBox.new()
	_radius.min_value = 0.1
	_radius.max_value = 100.0
	_radius.step = 0.1
	_radius.value = 4.0
	_radius.hint_tooltip = "Radio del pincel en unidades locales del terreno."
	add_control_to_container(CONTAINER_SPATIAL_EDITOR_MENU, _radius)

	_strength_label = Label.new()
	_strength_label.text = "Fuerza"
	add_control_to_container(CONTAINER_SPATIAL_EDITOR_MENU, _strength_label)
	_strength = SpinBox.new()
	_strength.min_value = -100.0
	_strength.max_value = 100.0
	_strength.step = 0.1
	_strength.value = 1.0
	_strength.hint_tooltip = "Elevación por clic; los valores negativos bajan el terreno."
	add_control_to_container(CONTAINER_SPATIAL_EDITOR_MENU, _strength)

	var selection = get_editor_interface().get_selection()
	selection.connect("selection_changed", self, "_on_selection_changed")
	_on_selection_changed()

func _exit_tree():
	var selection = get_editor_interface().get_selection()
	if selection.is_connected("selection_changed", self, "_on_selection_changed"):
		selection.disconnect("selection_changed", self, "_on_selection_changed")
	remove_control_from_container(CONTAINER_SPATIAL_EDITOR_MENU, _brush_button)
	remove_control_from_container(CONTAINER_SPATIAL_EDITOR_MENU, _radius_label)
	remove_control_from_container(CONTAINER_SPATIAL_EDITOR_MENU, _radius)
	remove_control_from_container(CONTAINER_SPATIAL_EDITOR_MENU, _strength_label)
	remove_control_from_container(CONTAINER_SPATIAL_EDITOR_MENU, _strength)
	_brush_button.queue_free()
	_radius_label.queue_free()
	_radius.queue_free()
	_strength_label.queue_free()
	_strength.queue_free()

func _find_selected_terrain():
	var selected_nodes = get_editor_interface().get_selection().get_selected_nodes()
	for node in selected_nodes:
		if node is Terrain3D:
			return node
	return null

func _on_selection_changed():
	_terrain = _find_selected_terrain()
	if not is_instance_valid(_terrain) and _brush_active:
		_brush_active = false
		_brush_button.pressed = false
	_brush_button.disabled = not is_instance_valid(_terrain)

func _on_brush_toggled(enabled):
	if not enabled:
		_terrain = null
		_brush_active = false
		return

	_terrain = _find_selected_terrain()
	if not is_instance_valid(_terrain):
		_brush_button.pressed = false
		_brush_active = false
		return
	_brush_active = true

func _heightmap_image():
	var source = _terrain.get_heightmap()
	if source == null:
		return null
	var image = source.get_data()
	if image == null or image.empty():
		return null
	if image.is_compressed() and image.decompress() != OK:
		push_error("No se pudo descomprimir la textura de altura de Terrain3D.")
		return null
	return image

func _brush_rect(local_position, radius, image):
	var size = _terrain.get_terrain_size()
	var center_x = (local_position.x / size.x + 0.5) * (image.get_width() - 1)
	var center_y = (local_position.z / size.y + 0.5) * (image.get_height() - 1)
	var radius_x = radius / size.x * (image.get_width() - 1)
	var radius_y = radius / size.y * (image.get_height() - 1)
	var start_x = max(0, int(floor(center_x - radius_x)))
	var end_x = min(image.get_width() - 1, int(ceil(center_x + radius_x)))
	var start_y = max(0, int(floor(center_y - radius_y)))
	var end_y = min(image.get_height() - 1, int(ceil(center_y + radius_y)))
	return Rect2(start_x, start_y, end_x - start_x + 1, end_y - start_y + 1)

func forward_spatial_gui_input(camera, event):
	if not _brush_active or not is_instance_valid(_terrain):
		return false
	if not (event is InputEventMouseButton):
		return false
	if event.button_index != BUTTON_LEFT or not event.pressed:
		return false
	if _strength.value == 0:
		return true

	var collision_was_enabled = _terrain.is_collision_enabled()
	if not collision_was_enabled:
		_terrain.set_collision_enabled(true)
	var world = _terrain.get_world()
	if world == null:
		if not collision_was_enabled:
			_terrain.set_collision_enabled(false)
		return false
	var space_state = world.direct_space_state
	if space_state == null:
		if not collision_was_enabled:
			_terrain.set_collision_enabled(false)
		return false
	var origin = camera.project_ray_origin(event.position)
	var destination = origin + camera.project_ray_normal(event.position) * 10000.0
	var hit = space_state.intersect_ray(origin, destination)
	if not collision_was_enabled:
		_terrain.set_collision_enabled(false)
	if hit.empty() or hit.collider != _terrain.get_node("TerrainCollision"):
		return false

	var local_position = _terrain.global_transform.affine_inverse().xform(hit.position)
	var image = _heightmap_image()
	if image == null:
		push_error("Asigna una textura de altura legible antes de esculpir Terrain3D.")
		return true
	var region = _brush_rect(local_position, _radius.value, image)
	if region.size.x <= 0 or region.size.y <= 0:
		return true
	var before = image.get_rect(region)
	if not _terrain.sculpt_height_at(local_position, _radius.value, _strength.value):
		return true
	var edited_image = _heightmap_image()
	var after = edited_image.get_rect(region) if edited_image != null else null
	if after == null:
		push_error("No se pudo conservar el resultado del pincel Terrain3D.")
		return true

	var undo_redo = get_undo_redo()
	undo_redo.create_action("Esculpir terreno Terrain3D")
	undo_redo.add_do_method(_terrain, "set_heightmap_region", after, region.position)
	undo_redo.add_undo_method(_terrain, "set_heightmap_region", before, region.position)
	undo_redo.commit_action()
	return true
