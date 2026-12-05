/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#ifndef VEXASTUDIO_DIAGNOSTICS_H
#define VEXASTUDIO_DIAGNOSTICS_H

#include "scene/gui/control.h"

class Label;

class VexaDiagnostics : public Control {

	GDCLASS(VexaDiagnostics, Control);

	Label *metrics_label;
	bool enabled;
	float update_interval;
	float time_since_update;

	void _update_metrics();

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	void set_enabled(bool p_enabled);
	bool is_enabled() const;

	void set_update_interval(float p_seconds);
	float get_update_interval() const;

	VexaDiagnostics();
};

#endif
