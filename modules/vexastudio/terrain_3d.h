/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#ifndef VEXASTUDIO_TERRAIN_3D_H
#define VEXASTUDIO_TERRAIN_3D_H

#include "core/image.h"
#include "scene/3d/mesh_instance.h"
#include "scene/resources/texture.h"

class CollisionShape;
class StaticBody;

class Terrain3D : public MeshInstance {

	GDCLASS(Terrain3D, MeshInstance);

	Ref<Texture> heightmap;
	Vector2 terrain_size;
	float height_scale;
	int resolution;
	bool collision_enabled;
	CollisionShape *collision_shape;

	void _set_heightmap_image(const Ref<Image> &p_image);
	void _rebuild();

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	void set_heightmap(const Ref<Texture> &p_heightmap);
	Ref<Texture> get_heightmap() const;

	void set_terrain_size(const Vector2 &p_size);
	Vector2 get_terrain_size() const;

	void set_height_scale(float p_scale);
	float get_height_scale() const;

	void set_resolution(int p_resolution);
	int get_resolution() const;

	void set_collision_enabled(bool p_enabled);
	bool is_collision_enabled() const;

	bool sculpt_height_at(const Vector3 &p_local_position, float p_radius, float p_strength);
	bool set_heightmap_region(const Ref<Image> &p_image, const Vector2 &p_position);
	void rebuild();

	Terrain3D();
};

#endif
