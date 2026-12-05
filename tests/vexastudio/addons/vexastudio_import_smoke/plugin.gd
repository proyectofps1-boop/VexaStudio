tool
extends EditorPlugin

var _checks_remaining = 90
var _timer

func _enter_tree():
    var fixture = File.new()
    if not fixture.file_exists("res://blender_cube.glb"):
        var smoke_request = File.new()
        if not smoke_request.file_exists("res://native_smoke_trigger.txt"):
            return
        call_deferred("_run_native_smoke_test")
        return
    _timer = Timer.new()
    _timer.wait_time = 1.0
    _timer.connect("timeout", self, "_check_import")
    add_child(_timer)
    _timer.start()
    _check_import()

func _run_native_smoke_test():
    var smoke_script = load("res://smoke_logic.gd")
    if smoke_script == null:
        _finish_native("VEXASTUDIO_NATIVE_SMOKE_FAILED: could not load smoke_logic.gd", 1)
        return

    var smoke_test = smoke_script.new()
    if not smoke_test.run(get_tree().root):
        _finish_native("VEXASTUDIO_NATIVE_SMOKE_FAILED: a tool assertion failed", 1)
        return
    _finish_native("VEXASTUDIO_NATIVE_SMOKE_OK", 0)

func _finish_native(result, exit_code):
    var output = File.new()
    if output.open("res://native_smoke_result.txt", File.WRITE) != OK:
        push_error("Could not write native smoke-test result")
        get_tree().quit(1)
        return
    output.store_line(result)
    output.close()
    get_tree().quit(exit_code)

func _check_import():
    var import_metadata = File.new()
    var error = import_metadata.open("res://blender_cube.glb.import", File.READ)
    if error != OK:
        _checks_remaining -= 1
        if _checks_remaining <= 0:
            _finish("VEXASTUDIO_GLTF_IMPORT_FAILED", 1)
        return
    import_metadata.close()

    var imported_scene = ResourceLoader.load("res://blender_cube.glb")
    if imported_scene is PackedScene:
        _finish("VEXASTUDIO_GLTF_IMPORT_OK", 0)
        return

    _checks_remaining -= 1
    if _checks_remaining <= 0:
        _finish("VEXASTUDIO_GLTF_IMPORT_FAILED", 1)

func _finish(result, exit_code):
    _timer.stop()
    var output = File.new()
    var error = output.open("res://blender_import_result.txt", File.WRITE)
    if error != OK:
        push_error("Could not write Blender import smoke-test result")
        get_tree().quit(1)
        return
    output.store_line(result)
    output.close()
    get_tree().quit(exit_code)
