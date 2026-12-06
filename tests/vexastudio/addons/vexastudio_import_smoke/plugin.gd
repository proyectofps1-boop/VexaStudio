tool
extends EditorPlugin

var _checks_remaining = 90
var _timer

func _enter_tree():
    var fixture = File.new()
    if not fixture.file_exists("res://blender_cube.glb"):
        return
    _timer = Timer.new()
    _timer.wait_time = 1.0
    _timer.connect("timeout", self, "_check_import")
    add_child(_timer)
    _timer.start()
    _check_import()

func _check_import():
    var import_metadata = File.new()
    var error = import_metadata.open("res://blender_cube.glb.import", File.READ)
    if error != OK:
        _checks_remaining -= 1
        if _checks_remaining <= 0:
            _finish("VEXASTUDIO_GLTF_IMPORT_FAILED")
        return
    import_metadata.close()

    var imported_scene = ResourceLoader.load("res://blender_cube.glb")
    if imported_scene is PackedScene:
        _finish("VEXASTUDIO_GLTF_IMPORT_OK")
        return

    _checks_remaining -= 1
    if _checks_remaining <= 0:
        _finish("VEXASTUDIO_GLTF_IMPORT_FAILED")

func _finish(result):
    _timer.stop()
    var output = File.new()
    var error = output.open("res://blender_import_result.txt", File.WRITE)
    if error != OK:
        push_error("Could not write Blender import smoke-test result")
        get_tree().quit()
        return
    output.store_line(result)
    output.close()
    get_tree().quit()
