/* Copyright (c) VexaStudio contributors. SPDX-License-Identifier: MIT */
#include "terrain_3d.h"

#include "core/math/math_defs.h"
#include "core/math/math_funcs.h"
#include "core/image.h"
#include "scene/3d/collision_shape.h"
#include "scene/3d/physics_body.h"
#include "scene/resources/concave_polygon_shape.h"
#include "scene/resources/surface_tool.h"

void Terrain3D::set_heightmap(const Ref<Texture> &p_heightmap) {
	heightmap = p_heightmap;
	_rebuild();
}

Ref<Texture> Terrain3D::get_heightmap() const {
	return heightmap;
}

void Terrain3D::set_terrain_size(const Vector2 &p_size) {
	terrain_size.x = MAX(0.1, p_size.x);
	terrain_size.y = MAX(0.1, p_size.y);
	_rebuild();
}

Vector2 Terrain3D::get_terrain_size() const {
	return terrain_size;
}

void Terrain3D::set_height_scale(float p_scale) {
	height_scale = MAX(0.0, p_scale);
	_rebuild();
}

float Terrain3D::get_height_scale() const {
	return height_scale;
}

void Terrain3D::set_resolution(int p_resolution) {
	resolution = CLAMP(p_resolution, 2, 256);
	_rebuild();
}

int Terrain3D::get_resolution() const {
	return resolution;
}

void Terrain3D::set_collision_enabled(bool p_enabled) {
	collision_enabled = p_enabled;
	_rebuild();
}

bool Terrain3D::is_collision_enabled() const {
	return collision_enabled;
}

void Terrain3D::_set_heightmap_image(const Ref<Image> &p_image) {
	uint32_t texture_flags = Texture::FLAG_FILTER;
	ImageTexture *image_texture = Object::cast_to<ImageTexture>(heightmap.ptr());
	if (image_texture) {
		texture_flags = image_texture->get_flags();
	}
	Ref<ImageTexture> edited_heightmap;
	edited_heightmap.instance();
	edited_heightmap->create_from_image(p_image, texture_flags);
	heightmap = edited_heightmap;
}

bool Terrain3D::sculpt_height_at(const Vector3 &p_local_position, float p_radius, float p_strength) {
	if (!heightmap.is_valid()) {
		ERR_PRINT("Terrain3D cannot sculpt without a readable heightmap.");
		return false;
	}
	if (p_radius <= 0.0 || p_strength == 0.0 || height_scale <= 0.0) {
		ERR_PRINT("Terrain3D sculpting requires a positive radius and height scale, and a non-zero strength.");
		return false;
	}

	Ref<Image> image = heightmap->get_data();
	if (image.is_null() || image->empty()) {
		ERR_PRINT("Terrain3D received a heightmap without readable image data.");
		return false;
	}
	if (image->is_compressed() && image->decompress() != OK) {
		ERR_PRINT("Terrain3D could not decompress the assigned heightmap.");
		return false;
	}

	const int image_width = image->get_width();
	const int image_height = image->get_height();
	if (image_width < 1 || image_height < 1) {
		ERR_PRINT("Terrain3D cannot sculpt an empty heightmap.");
		return false;
	}

	const float center_x = (p_local_position.x / terrain_size.x + 0.5) * (image_width - 1);
	const float center_y = (p_local_position.z / terrain_size.y + 0.5) * (image_height - 1);
	const float radius_x = p_radius / terrain_size.x * (image_width - 1);
	const float radius_y = p_radius / terrain_size.y * (image_height - 1);
	const int start_x = MAX(0, (int)Math::floor(center_x - radius_x));
	const int end_x = MIN(image_width - 1, (int)Math::ceil(center_x + radius_x));
	const int start_y = MAX(0, (int)Math::floor(center_y - radius_y));
	const int end_y = MIN(image_height - 1, (int)Math::ceil(center_y + radius_y));

	int changed_pixels = 0;
	image->lock();
	for (int y = start_y; y <= end_y; y++) {
		const float local_z = ((float)y / MAX(1, image_height - 1) - 0.5) * terrain_size.y;
		const float distance_z = local_z - p_local_position.z;
		for (int x = start_x; x <= end_x; x++) {
			const float local_x = ((float)x / MAX(1, image_width - 1) - 0.5) * terrain_size.x;
			const float distance_x = local_x - p_local_position.x;
			const float distance = Math::sqrt(distance_x * distance_x + distance_z * distance_z);
			if (distance >= p_radius) {
				continue;
			}

			const float normalized_distance = distance / p_radius;
			const float falloff = 1.0 - normalized_distance * normalized_distance * (3.0 - 2.0 * normalized_distance);
			Color pixel = image->get_pixel(x, y);
			const float new_height = CLAMP(pixel.r + p_strength * falloff / height_scale, 0.0, 1.0);
			if (!Math::is_equal_approx(pixel.r, new_height)) {
				pixel.r = new_height;
				image->set_pixel(x, y, pixel);
				changed_pixels++;
			}
		}
	}
	image->unlock();

	if (changed_pixels == 0) {
		return false;
	}

	_set_heightmap_image(image);
	_rebuild();
	return true;
}

bool Terrain3D::set_heightmap_region(const Ref<Image> &p_image, const Vector2 &p_position) {
	if (!heightmap.is_valid() || p_image.is_null() || p_image->empty()) {
		ERR_PRINT("Terrain3D cannot restore an empty heightmap region.");
		return false;
	}
	Ref<Image> region = p_image;
	if (region->is_compressed() && region->decompress() != OK) {
		ERR_PRINT("Terrain3D could not decompress the heightmap region.");
		return false;
	}
	Ref<Image> image = heightmap->get_data();
	if (image.is_null() || image->empty()) {
		ERR_PRINT("Terrain3D received a heightmap without readable image data.");
		return false;
	}
	if (image->is_compressed() && image->decompress() != OK) {
		ERR_PRINT("Terrain3D could not decompress the assigned heightmap.");
		return false;
	}
	if (image->get_format() != region->get_format()) {
		ERR_PRINT("Terrain3D heightmap region format does not match the heightmap.");
		return false;
	}

	const int start_x = (int)p_position.x;
	const int start_y = (int)p_position.y;
	if (!Math::is_equal_approx(p_position.x, start_x) || !Math::is_equal_approx(p_position.y, start_y) ||
			start_x < 0 || start_y < 0 ||
			start_x + region->get_width() > image->get_width() ||
			start_y + region->get_height() > image->get_height()) {
		ERR_PRINT("Terrain3D heightmap region is outside the image bounds.");
		return false;
	}

	image->blit_rect(region, Rect2(Vector2(), region->get_size()), p_position);
	_set_heightmap_image(image);
	_rebuild();
	return true;
}

void Terrain3D::rebuild() {
	_rebuild();
}

void Terrain3D::_rebuild() {
	if (!collision_shape)
		return;

	Ref<Image> image;
	int image_width = 0;
	int image_height = 0;
	if (heightmap.is_valid()) {
		image = heightmap->get_data();
		if (image.is_null() || image->empty()) {
			ERR_PRINT("Terrain3D received a heightmap without readable image data.");
			image.unref();
		}
		if (image.is_valid() && image->is_compressed()) {
			if (image->decompress() != OK) {
				ERR_PRINT("Terrain3D could not decompress the assigned heightmap.");
				image.unref();
			}
		}
		if (image.is_valid() && !image->empty()) {
			image_width = image->get_width();
			image_height = image->get_height();
			image->lock();
		}
	}

	Ref<SurfaceTool> surface;
	surface.instance();
	surface->begin(Mesh::PRIMITIVE_TRIANGLES);
	surface->add_smooth_group(true);
	PoolVector<Vector3> collision_faces;

	for (int z = 0; z < resolution - 1; z++) {
		for (int x = 0; x < resolution - 1; x++) {
			Vector3 vertices[4];
			const int grid_x[4] = { x, x + 1, x, x + 1 };
			const int grid_z[4] = { z, z, z + 1, z + 1 };

			for (int i = 0; i < 4; i++) {
				const float u = (float)grid_x[i] / (resolution - 1);
				const float v = (float)grid_z[i] / (resolution - 1);
				float height = 0.0;
				if (image.is_valid() && image_width > 0 && image_height > 0) {
					const int sample_x = MIN(image_width - 1, (int)(u * (image_width - 1)));
					const int sample_y = MIN(image_height - 1, (int)(v * (image_height - 1)));
					height = image->get_pixel(sample_x, sample_y).r * height_scale;
				}
				vertices[i] = Vector3((u - 0.5) * terrain_size.x, height, (v - 0.5) * terrain_size.y);
			}

			const int triangle_indices[6] = { 0, 2, 1, 1, 2, 3 };
			for (int i = 0; i < 6; i++) {
				const int index = triangle_indices[i];
				const float u = (float)grid_x[index] / (resolution - 1);
				const float v = (float)grid_z[index] / (resolution - 1);
				surface->add_uv(Vector2(u, v));
				surface->add_vertex(vertices[index]);
				collision_faces.push_back(vertices[index]);
			}
		}
	}

	if (image.is_valid() && image_width > 0 && image_height > 0) {
		image->unlock();
	}

	surface->generate_normals();
	surface->index();
	set_mesh(surface->commit());

	if (collision_enabled) {
		Ref<ConcavePolygonShape> shape;
		shape.instance();
		shape->set_faces(collision_faces);
		collision_shape->set_shape(shape);
	}
	collision_shape->set_disabled(!collision_enabled);
}

void Terrain3D::_notification(int p_what) {
	if (p_what == NOTIFICATION_ENTER_TREE) {
		_rebuild();
	}
}

void Terrain3D::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_heightmap", "heightmap"), &Terrain3D::set_heightmap);
	ClassDB::bind_method(D_METHOD("get_heightmap"), &Terrain3D::get_heightmap);
	ClassDB::bind_method(D_METHOD("set_terrain_size", "size"), &Terrain3D::set_terrain_size);
	ClassDB::bind_method(D_METHOD("get_terrain_size"), &Terrain3D::get_terrain_size);
	ClassDB::bind_method(D_METHOD("set_height_scale", "scale"), &Terrain3D::set_height_scale);
	ClassDB::bind_method(D_METHOD("get_height_scale"), &Terrain3D::get_height_scale);
	ClassDB::bind_method(D_METHOD("set_resolution", "resolution"), &Terrain3D::set_resolution);
	ClassDB::bind_method(D_METHOD("get_resolution"), &Terrain3D::get_resolution);
	ClassDB::bind_method(D_METHOD("set_collision_enabled", "enabled"), &Terrain3D::set_collision_enabled);
	ClassDB::bind_method(D_METHOD("is_collision_enabled"), &Terrain3D::is_collision_enabled);
	ClassDB::bind_method(D_METHOD("sculpt_height_at", "local_position", "radius", "strength"), &Terrain3D::sculpt_height_at);
	ClassDB::bind_method(D_METHOD("set_heightmap_region", "image", "position"), &Terrain3D::set_heightmap_region);
	ClassDB::bind_method(D_METHOD("rebuild"), &Terrain3D::rebuild);

	ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "heightmap", PROPERTY_HINT_RESOURCE_TYPE, "Texture"), "set_heightmap", "get_heightmap");
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR2, "terrain_size"), "set_terrain_size", "get_terrain_size");
	ADD_PROPERTY(PropertyInfo(Variant::REAL, "height_scale", PROPERTY_HINT_RANGE, "0,1000,0.1"), "set_height_scale", "get_height_scale");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "resolution", PROPERTY_HINT_RANGE, "2,256,1"), "set_resolution", "get_resolution");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "collision_enabled"), "set_collision_enabled", "is_collision_enabled");
}

Terrain3D::Terrain3D() {
	terrain_size = Vector2(100, 100);
	height_scale = 20.0;
	resolution = 64;
	collision_enabled = false;

	StaticBody *collision_body = memnew(StaticBody);
	collision_body->set_name("TerrainCollision");
	add_child(collision_body);
	collision_shape = memnew(CollisionShape);
	collision_shape->set_name("CollisionShape");
	collision_shape->set_disabled(true);
	collision_body->add_child(collision_shape);

	_rebuild();
}
