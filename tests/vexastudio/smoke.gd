extends SceneTree

func _init():
	var smoke_test = load("res://smoke_logic.gd").new()
	var passed = smoke_test.run(root)

	var result_file = File.new()
	if result_file.open("res://smoke_result.txt", File.WRITE) != OK:
		printerr("VexaStudio smoke test failed: Could not write the smoke-test result")
		quit()
		return
	result_file.store_line("VEXASTUDIO_SMOKE_OK" if passed else "VEXASTUDIO_SMOKE_FAILED")
	result_file.close()
	quit()
