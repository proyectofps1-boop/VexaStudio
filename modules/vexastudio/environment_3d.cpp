/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#include "environment_3d.h"

#include "core/engine.h"
#include "core/math/math_funcs.h"
#include "scene/3d/light.h"
#include "scene/resources/environment.h"

void Environment3D::set_time_of_day(float p_time) {
	time_of_day = Math::fposmod(p_time, 24.0f);
	_update_environment();
}

float Environment3D::get_time_of_day() const {
	return time_of_day;
}

void Environment3D::set_day_length_seconds(float p_seconds) {
	day_length_seconds = MAX(1.0, p_seconds);
}

float Environment3D::get_day_length_seconds() const {
	return day_length_seconds;
}

void Environment3D::set_animate_time(bool p_enabled) {
	animate_time = p_enabled;
	set_process(animate_time && !Engine::get_singleton()->is_editor_hint());
}

bool Environment3D::is_time_animated() const {
	return animate_time;
}

void Environment3D::set_sun_light_path(const NodePath &p_path) {
	sun_light_path = p_path;
	_update_environment();
}

NodePath Environment3D::get_sun_light_path() const {
	return sun_light_path;
}

void Environment3D::set_fog_enabled(bool p_enabled) {
	fog_enabled = p_enabled;
	_update_environment();
}

bool Environment3D::is_fog_enabled() const {
	return fog_enabled;
}

void Environment3D::set_fog_start_distance(float p_distance) {
	fog_start_distance = MAX(0.0, p_distance);
	_update_environment();
}

float Environment3D::get_fog_start_distance() const {
	return fog_start_distance;
}

void Environment3D::set_fog_curve(float p_curve) {
	fog_curve = MAX(0.01, p_curve);
	_update_environment();
}

float Environment3D::get_fog_curve() const {
	return fog_curve;
}

void Environment3D::_update_environment() {
	Ref<Environment> environment = get_environment();
	if (environment.is_null()) {
		return;
	}

	const float daylight = CLAMP(Math::sin((time_of_day - 6.0) * Math_PI / 12.0), 0.0, 1.0);
	const Color night_sky(0.025, 0.035, 0.09);
	const Color day_sky(0.38, 0.62, 0.9);
	const Color sky_color = night_sky.linear_interpolate(day_sky, daylight);

	environment->set_background(Environment::BG_COLOR);
	environment->set_bg_color(sky_color);
	environment->set_ambient_light_color(sky_color.lightened(0.25));
	environment->set_ambient_light_energy(0.15 + daylight * 0.85);
	environment->set_fog_enabled(fog_enabled);
	environment->set_fog_color(sky_color);
	environment->set_fog_depth_enabled(fog_enabled);
	environment->set_fog_depth_begin(fog_start_distance);
	environment->set_fog_depth_curve(fog_curve);

	if (sun_light_path != NodePath() && has_node(sun_light_path)) {
		DirectionalLight *sun = Object::cast_to<DirectionalLight>(get_node(sun_light_path));
		if (sun) {
			Vector3 rotation = sun->get_rotation_degrees();
			rotation.x = time_of_day * 15.0 - 90.0;
			sun->set_rotation_degrees(rotation);
			sun->set_color(Color(1.0, 0.92, 0.78).linear_interpolate(Color(0.35, 0.43, 0.7), 1.0 - daylight));
			sun->set_param(Light::PARAM_ENERGY, daylight);
		}
	}
}

void Environment3D::_notification(int p_what) {
	WorldEnvironment::_notification(p_what);
	if (p_what == NOTIFICATION_ENTER_TREE) {
		set_process(animate_time && !Engine::get_singleton()->is_editor_hint());
		_update_environment();
	} else if (p_what == NOTIFICATION_PROCESS && animate_time && !Engine::get_singleton()->is_editor_hint()) {
		time_of_day = Math::fposmod(time_of_day + (24.0f * get_process_delta_time() / day_length_seconds), 24.0f);
		_update_environment();
	}
}

void Environment3D::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_time_of_day", "time"), &Environment3D::set_time_of_day);
	ClassDB::bind_method(D_METHOD("get_time_of_day"), &Environment3D::get_time_of_day);
	ClassDB::bind_method(D_METHOD("set_day_length_seconds", "seconds"), &Environment3D::set_day_length_seconds);
	ClassDB::bind_method(D_METHOD("get_day_length_seconds"), &Environment3D::get_day_length_seconds);
	ClassDB::bind_method(D_METHOD("set_animate_time", "enabled"), &Environment3D::set_animate_time);
	ClassDB::bind_method(D_METHOD("is_time_animated"), &Environment3D::is_time_animated);
	ClassDB::bind_method(D_METHOD("set_sun_light_path", "path"), &Environment3D::set_sun_light_path);
	ClassDB::bind_method(D_METHOD("get_sun_light_path"), &Environment3D::get_sun_light_path);
	ClassDB::bind_method(D_METHOD("set_fog_enabled", "enabled"), &Environment3D::set_fog_enabled);
	ClassDB::bind_method(D_METHOD("is_fog_enabled"), &Environment3D::is_fog_enabled);
	ClassDB::bind_method(D_METHOD("set_fog_start_distance", "distance"), &Environment3D::set_fog_start_distance);
	ClassDB::bind_method(D_METHOD("get_fog_start_distance"), &Environment3D::get_fog_start_distance);
	ClassDB::bind_method(D_METHOD("set_fog_curve", "curve"), &Environment3D::set_fog_curve);
	ClassDB::bind_method(D_METHOD("get_fog_curve"), &Environment3D::get_fog_curve);

	ADD_PROPERTY(PropertyInfo(Variant::REAL, "time_of_day", PROPERTY_HINT_RANGE, "0,24,0.01"), "set_time_of_day", "get_time_of_day");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "animate_time"), "set_animate_time", "is_time_animated");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "day_length_seconds", PROPERTY_HINT_RANGE, "1,86400,1"), "set_day_length_seconds", "get_day_length_seconds");
	ADD_PROPERTY(PropertyInfo(Variant::NODE_PATH, "sun_light_path"), "set_sun_light_path", "get_sun_light_path");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "fog_enabled"), "set_fog_enabled", "is_fog_enabled");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "fog_start_distance", PROPERTY_HINT_RANGE, "0,10000,1"), "set_fog_start_distance", "get_fog_start_distance");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "fog_curve", PROPERTY_HINT_RANGE, "0.01,8,0.01"), "set_fog_curve", "get_fog_curve");
}

Environment3D::Environment3D() {
	time_of_day = 12.0;
	day_length_seconds = 600.0;
	fog_start_distance = 100.0;
	fog_curve = 1.0;
	animate_time = false;
	fog_enabled = false;

	Ref<Environment> environment;
	environment.instance();
	set_environment(environment);
	_update_environment();
}
