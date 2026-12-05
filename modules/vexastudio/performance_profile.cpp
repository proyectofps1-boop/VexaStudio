/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#include "performance_profile.h"

#include "core/engine.h"

void PerformanceProfile::_apply_profile() {
	switch (profile) {
		case PROFILE_POWER_SAVING:
			Engine::get_singleton()->set_target_fps(30);
			break;
		case PROFILE_BALANCED:
			Engine::get_singleton()->set_target_fps(60);
			break;
		case PROFILE_UNCAPPED:
			Engine::get_singleton()->set_target_fps(0);
			break;
	}
}

void PerformanceProfile::set_profile(Profile p_profile) {
	if (p_profile < PROFILE_POWER_SAVING || p_profile > PROFILE_UNCAPPED) {
		ERR_PRINT("PerformanceProfile received an unknown profile.");
		return;
	}
	profile = p_profile;
	_apply_profile();
}

PerformanceProfile::Profile PerformanceProfile::get_profile() const {
	return profile;
}

void PerformanceProfile::_notification(int p_what) {
	Node::_notification(p_what);
	if (p_what == NOTIFICATION_ENTER_TREE) {
		_apply_profile();
	}
}

void PerformanceProfile::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_profile", "profile"), &PerformanceProfile::set_profile);
	ClassDB::bind_method(D_METHOD("get_profile"), &PerformanceProfile::get_profile);

	BIND_ENUM_CONSTANT(PROFILE_POWER_SAVING);
	BIND_ENUM_CONSTANT(PROFILE_BALANCED);
	BIND_ENUM_CONSTANT(PROFILE_UNCAPPED);

	ADD_PROPERTY(PropertyInfo(Variant::INT, "profile", PROPERTY_HINT_ENUM, "Ahorro de energia,Equilibrado,Sin limite"), "set_profile", "get_profile");
}

PerformanceProfile::PerformanceProfile() {
	profile = PROFILE_BALANCED;
}
