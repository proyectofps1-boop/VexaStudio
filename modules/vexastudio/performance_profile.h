/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#ifndef VEXASTUDIO_PERFORMANCE_PROFILE_H
#define VEXASTUDIO_PERFORMANCE_PROFILE_H

#include "scene/main/node.h"

class PerformanceProfile : public Node {

	GDCLASS(PerformanceProfile, Node);

public:
	enum Profile {
		PROFILE_POWER_SAVING,
		PROFILE_BALANCED,
		PROFILE_UNCAPPED
	};

private:
	Profile profile;
	int previous_target_fps;
	bool profile_applied;

	void _apply_profile();

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	void set_profile(Profile p_profile);
	Profile get_profile() const;

	PerformanceProfile();
};

VARIANT_ENUM_CAST(PerformanceProfile::Profile);

#endif
