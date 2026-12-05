/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#ifndef VEXASTUDIO_PLAYER_INTERFACE_H
#define VEXASTUDIO_PLAYER_INTERFACE_H

#include "scene/gui/control.h"

class Label;
class ProgressBar;

class PlayerInterface : public Control {

	GDCLASS(PlayerInterface, Control);

	float health;
	float max_health;
	float stamina;
	float max_stamina;
	int ammunition;
	bool crosshair_enabled;

	Label *health_label;
	Label *stamina_label;
	Label *ammunition_label;
	Label *crosshair;
	ProgressBar *health_bar;
	ProgressBar *stamina_bar;

	void _update_display();
	void _configure_layout();

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	void set_health(float p_health);
	float get_health() const;

	void set_max_health(float p_max_health);
	float get_max_health() const;

	void set_stamina(float p_stamina);
	float get_stamina() const;

	void set_max_stamina(float p_max_stamina);
	float get_max_stamina() const;

	void set_ammunition(int p_ammunition);
	int get_ammunition() const;

	void set_crosshair_enabled(bool p_enabled);
	bool is_crosshair_enabled() const;

	PlayerInterface();
};

#endif
