/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#ifndef VEXASTUDIO_TERRAIN_3D_H
#define VEXASTUDIO_TERRAIN_3D_H

#include "scene/3d/mesh_instance.h"
#include "scene/resources/texture.h"

class CollisionShape;
class StaticBody;

class Terrain3D : public MeshInstance {

	GDCLASS(Terrain3D, MeshInstance);

	Ref<ImageTexture> heightmap;
	Vector2 terrain_size;
	float height_scale;
	int resolution;
	bool collision_enabled;
	CollisionShape *collision_shape;

	void _rebuild();

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	void set_heightmap(const Ref<ImageTexture> &p_heightmap);
	Ref<ImageTexture> get_heightmap() const;

	void set_terrain_size(const Vector2 &p_size);
	Vector2 get_terrain_size() const;

	void set_height_scale(float p_scale);
	float get_height_scale() const;

	void set_resolution(int p_resolution);
	int get_resolution() const;

	void set_collision_enabled(bool p_enabled);
	bool is_collision_enabled() const;

	void rebuild();

	Terrain3D();
};

#endif
