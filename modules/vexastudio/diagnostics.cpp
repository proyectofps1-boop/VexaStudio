/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#include "diagnostics.h"

#include "core/engine.h"
#include "main/performance.h"
#include "scene/gui/label.h"
#include "scene/gui/panel.h"

void VexaDiagnostics::set_enabled(bool p_enabled) {
	enabled = p_enabled;
	const bool active = enabled && !Engine::get_singleton()->is_editor_hint();
	set_visible(active);
	set_process(active);
	time_since_update = 0.0;
	if (active) {
		_update_metrics();
	}
}

bool VexaDiagnostics::is_enabled() const {
	return enabled;
}

void VexaDiagnostics::set_update_interval(float p_seconds) {
	update_interval = CLAMP(p_seconds, 0.1, 10.0);
}

float VexaDiagnostics::get_update_interval() const {
	return update_interval;
}

void VexaDiagnostics::_update_metrics() {
	Performance *performance = Performance::get_singleton();
	if (!performance) {
		return;
	}

	const double memory_megabytes = performance->get_monitor(Performance::MEMORY_STATIC) / (1024.0 * 1024.0);
	metrics_label->set_text(vformat(
			"VexaStudio | Rendimiento\nFPS: %d\nMemoria: %s MB\nObjetos: %d\nObjetos dibujados: %d",
			(int)performance->get_monitor(Performance::TIME_FPS),
			String::num(memory_megabytes, 1),
			(int)performance->get_monitor(Performance::OBJECT_COUNT),
			(int)performance->get_monitor(Performance::RENDER_OBJECTS_IN_FRAME)));
}

void VexaDiagnostics::_notification(int p_what) {
	Control::_notification(p_what);
	if (p_what == NOTIFICATION_PROCESS && enabled) {
		time_since_update += get_process_delta_time();
		if (time_since_update >= update_interval) {
			time_since_update = 0.0;
			_update_metrics();
		}
	}
}

void VexaDiagnostics::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_enabled", "enabled"), &VexaDiagnostics::set_enabled);
	ClassDB::bind_method(D_METHOD("is_enabled"), &VexaDiagnostics::is_enabled);
	ClassDB::bind_method(D_METHOD("set_update_interval", "seconds"), &VexaDiagnostics::set_update_interval);
	ClassDB::bind_method(D_METHOD("get_update_interval"), &VexaDiagnostics::get_update_interval);

	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "enabled"), "set_enabled", "is_enabled");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "update_interval", PROPERTY_HINT_RANGE, "0.1,10,0.1"), "set_update_interval", "get_update_interval");
}

VexaDiagnostics::VexaDiagnostics() {
	enabled = false;
	update_interval = 0.5;
	time_since_update = 0.0;

	set_anchor(MARGIN_RIGHT, 1.0);
	set_anchor(MARGIN_BOTTOM, 1.0);
	set_margin(MARGIN_LEFT, 16);
	set_margin(MARGIN_TOP, 16);
	set_margin(MARGIN_RIGHT, -16);
	set_margin(MARGIN_BOTTOM, -16);

	Panel *panel = memnew(Panel);
	panel->set_name("MetricsPanel");
	panel->set_margin(MARGIN_RIGHT, 260);
	panel->set_margin(MARGIN_BOTTOM, 120);
	add_child(panel);

	metrics_label = memnew(Label);
	metrics_label->set_name("Metrics");
	metrics_label->set_margin(MARGIN_LEFT, 8);
	metrics_label->set_margin(MARGIN_TOP, 8);
	metrics_label->set_margin(MARGIN_RIGHT, 252);
	metrics_label->set_margin(MARGIN_BOTTOM, 112);
	panel->add_child(metrics_label);

	set_visible(false);
	set_process(false);
}
