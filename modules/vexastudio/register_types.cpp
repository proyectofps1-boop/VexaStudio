/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#include "register_types.h"

#include "core/class_db.h"
#include "diagnostics.h"
#include "environment_3d.h"
#include "performance_profile.h"
#include "player_interface.h"
#include "terrain_3d.h"

void register_vexastudio_types() {
	ClassDB::register_class<Terrain3D>();
	ClassDB::register_class<Environment3D>();
	ClassDB::register_class<PlayerInterface>();
	ClassDB::register_class<PerformanceProfile>();
	ClassDB::register_class<VexaDiagnostics>();
}

void unregister_vexastudio_types() {
}
