extends SceneTree

func _init():
	var smoke_test = load("res://smoke_logic.gd").new()
	if not smoke_test.run(root):
		quit(1)
		return

	var result_file = File.new()
	if result_file.open("res://smoke_result.txt", File.WRITE) != OK:
		printerr("VexaStudio smoke test failed: Could not write the smoke-test result")
		quit(1)
		return
	result_file.store_line("VEXASTUDIO_SMOKE_OK")
	result_file.close()
	quit()
