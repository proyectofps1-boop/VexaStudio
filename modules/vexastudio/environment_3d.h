/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#ifndef VEXASTUDIO_ENVIRONMENT_3D_H
#define VEXASTUDIO_ENVIRONMENT_3D_H

#include "scene/3d/scenario_fx.h"

class Environment3D : public WorldEnvironment {

	GDCLASS(Environment3D, WorldEnvironment);

	float time_of_day;
	float day_length_seconds;
	float fog_start_distance;
	float fog_curve;
	bool animate_time;
	bool fog_enabled;
	NodePath sun_light_path;

	void _update_environment();

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	void set_time_of_day(float p_time);
	float get_time_of_day() const;

	void set_day_length_seconds(float p_seconds);
	float get_day_length_seconds() const;

	void set_animate_time(bool p_enabled);
	bool is_time_animated() const;

	void set_sun_light_path(const NodePath &p_path);
	NodePath get_sun_light_path() const;

	void set_fog_enabled(bool p_enabled);
	bool is_fog_enabled() const;

	void set_fog_start_distance(float p_distance);
	float get_fog_start_distance() const;

	void set_fog_curve(float p_curve);
	float get_fog_curve() const;

	Environment3D();
};

#endif
