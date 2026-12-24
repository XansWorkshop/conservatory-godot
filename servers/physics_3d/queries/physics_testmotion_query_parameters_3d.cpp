/**************************************************************************/
/*  physics_testmotion_query_parameters_3d.cpp                            */
/**************************************************************************/
/*                         This file is part of:                          */
/*                             GODOT ENGINE                               */
/*                        https://godotengine.org                         */
/**************************************************************************/
/* Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md). */
/* Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.                  */
/*                                                                        */
/* Permission is hereby granted, free of charge, to any person obtaining  */
/* a copy of this software and associated documentation files (the        */
/* "Software"), to deal in the Software without restriction, including    */
/* without limitation the rights to use, copy, modify, merge, publish,    */
/* distribute, sublicense, and/or sell copies of the Software, and to     */
/* permit persons to whom the Software is furnished to do so, subject to  */
/* the following conditions:                                              */
/*                                                                        */
/* The above copyright notice and this permission notice shall be         */
/* included in all copies or substantial portions of the Software.        */
/*                                                                        */
/* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,        */
/* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF     */
/* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. */
/* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY   */
/* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,   */
/* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE      */
/* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                 */
/**************************************************************************/

#include "physics_testmotion_query_parameters_3d.h"

#include "core/object/class_db.h"
#include "core/variant/typed_array.h"

#ifndef DISABLE_DEPRECATED
TypedArray<RID> PhysicsTestMotionParameters3D::get_exclude_bodies() const {
	WARN_DEPRECATED_MSG(R"(The "exclude_bodies" property is deprecated, use "filter_bodies" and "filter_is_inclusion_list" instead.)");
	ERR_FAIL_COND_V_MSG(is_filter_inclusion_list(), TypedArray<RID>(), "Cannot get exclusion list because the filter is currently inclusive.");
	TypedArray<RID> filter;
	filter.resize(parameters.filter_bodies.size());

	int body_index = 0;
	for (RID body : parameters.filter_bodies) {
		filter[body_index++] = body;
	}

	return filter;
}

void PhysicsTestMotionParameters3D::set_exclude_bodies(const TypedArray<RID> &p_exclude) {
	WARN_DEPRECATED_MSG(R"(The "exclude_bodies" property is deprecated, use "filter_bodies" and "filter_is_inclusion_list" instead.)");
	set_filter_is_inclusion_list(false);
	parameters.filter_bodies.clear();
	for (int i = 0; i < p_exclude.size(); i++) {
		parameters.filter_bodies.insert(p_exclude[i]);
	}
}

TypedArray<uint64_t> PhysicsTestMotionParameters3D::get_exclude_objects() const {
	WARN_DEPRECATED_MSG(R"(The "exclude_objects" property is deprecated, use "filter_objects" and "filter_is_inclusion_list" instead.)");
	ERR_FAIL_COND_V_MSG(is_filter_inclusion_list(), TypedArray<RID>(), "Cannot get exclusion list because the filter is currently inclusive.");
	TypedArray<uint64_t> filter;
	filter.resize(parameters.filter_objects.size());

	int object_index = 0;
	for (ObjectID object_id : parameters.filter_objects) {
		filter[object_index++] = object_id;
	}

	return filter;
}

void PhysicsTestMotionParameters3D::set_exclude_objects(const TypedArray<uint64_t> &p_exclude) {
	WARN_DEPRECATED_MSG(R"(The "exclude_objects" property is deprecated, use "filter_objects" and "filter_is_inclusion_list" instead.)");
	set_filter_is_inclusion_list(false);
	parameters.filter_objects.clear();
	for (int i = 0; i < p_exclude.size(); ++i) {
		ObjectID object_id = p_exclude[i];
		ERR_CONTINUE(object_id.is_null());
		parameters.filter_objects.insert(object_id);
	}
}
#endif // !DISABLE_DEPRECATED

TypedArray<RID> PhysicsTestMotionParameters3D::get_filter_bodies() const {
	TypedArray<RID> filter;
	filter.resize(parameters.filter_bodies.size());

	int body_index = 0;
	for (RID body : parameters.filter_bodies) {
		filter[body_index++] = body;
	}

	return filter;
}

void PhysicsTestMotionParameters3D::set_filter_bodies(const TypedArray<RID> &p_filter) {
	parameters.filter_bodies.clear();
	for (int i = 0; i < p_filter.size(); i++) {
		parameters.filter_bodies.insert(p_filter[i]);
	}
}

TypedArray<uint64_t> PhysicsTestMotionParameters3D::get_filter_objects() const {
	TypedArray<uint64_t> filter;
	filter.resize(parameters.filter_objects.size());

	int object_index = 0;
	for (ObjectID object_id : parameters.filter_objects) {
		filter[object_index++] = object_id;
	}

	return filter;
}

void PhysicsTestMotionParameters3D::set_filter_objects(const TypedArray<uint64_t> &p_filter) {
	parameters.filter_objects.clear();
	for (int i = 0; i < p_filter.size(); ++i) {
		ObjectID object_id = p_filter[i];
		ERR_CONTINUE(object_id.is_null());
		parameters.filter_objects.insert(object_id);
	}
}

void PhysicsTestMotionParameters3D::_bind_methods() {
	ClassDB::bind_method(D_METHOD("get_from"), &PhysicsTestMotionParameters3D::get_from);
	ClassDB::bind_method(D_METHOD("set_from", "from"), &PhysicsTestMotionParameters3D::set_from);

	ClassDB::bind_method(D_METHOD("get_motion"), &PhysicsTestMotionParameters3D::get_motion);
	ClassDB::bind_method(D_METHOD("set_motion", "motion"), &PhysicsTestMotionParameters3D::set_motion);

	ClassDB::bind_method(D_METHOD("get_margin"), &PhysicsTestMotionParameters3D::get_margin);
	ClassDB::bind_method(D_METHOD("set_margin", "margin"), &PhysicsTestMotionParameters3D::set_margin);

	ClassDB::bind_method(D_METHOD("get_max_collisions"), &PhysicsTestMotionParameters3D::get_max_collisions);
	ClassDB::bind_method(D_METHOD("set_max_collisions", "max_collisions"), &PhysicsTestMotionParameters3D::set_max_collisions);

	ClassDB::bind_method(D_METHOD("is_collide_separation_ray_enabled"), &PhysicsTestMotionParameters3D::is_collide_separation_ray_enabled);
	ClassDB::bind_method(D_METHOD("set_collide_separation_ray_enabled", "enabled"), &PhysicsTestMotionParameters3D::set_collide_separation_ray_enabled);

#ifndef DISABLE_DEPRECATED
	ClassDB::bind_method(D_METHOD("get_exclude_bodies"), &PhysicsTestMotionParameters3D::get_exclude_bodies);
	ClassDB::bind_method(D_METHOD("set_exclude_bodies", "exclude_list"), &PhysicsTestMotionParameters3D::set_exclude_bodies);

	ClassDB::bind_method(D_METHOD("get_exclude_objects"), &PhysicsTestMotionParameters3D::get_exclude_objects);
	ClassDB::bind_method(D_METHOD("set_exclude_objects", "exclude_list"), &PhysicsTestMotionParameters3D::set_exclude_objects);
#endif // !DISABLE_DEPRECATED

	ClassDB::bind_method(D_METHOD("get_filter_bodies"), &PhysicsTestMotionParameters3D::get_filter_bodies);
	ClassDB::bind_method(D_METHOD("set_filter_bodies", "filter_list"), &PhysicsTestMotionParameters3D::set_filter_bodies);

	ClassDB::bind_method(D_METHOD("get_filter_objects"), &PhysicsTestMotionParameters3D::get_filter_objects);
	ClassDB::bind_method(D_METHOD("set_filter_objects", "filter_list"), &PhysicsTestMotionParameters3D::set_filter_objects);

	ClassDB::bind_method(D_METHOD("set_filter_is_inclusion_list", "enable"), &PhysicsTestMotionParameters3D::set_filter_is_inclusion_list);
	ClassDB::bind_method(D_METHOD("is_filter_inclusion_list"), &PhysicsTestMotionParameters3D::is_filter_inclusion_list);

	ClassDB::bind_method(D_METHOD("is_recovery_as_collision_enabled"), &PhysicsTestMotionParameters3D::is_recovery_as_collision_enabled);
	ClassDB::bind_method(D_METHOD("set_recovery_as_collision_enabled", "enabled"), &PhysicsTestMotionParameters3D::set_recovery_as_collision_enabled);

	ADD_PROPERTY(PropertyInfo(Variant::TRANSFORM3D, "from"), "set_from", "get_from");
	ADD_PROPERTY(PropertyInfo(Variant::VECTOR3, "motion"), "set_motion", "get_motion");
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "margin"), "set_margin", "get_margin");
	ADD_PROPERTY(PropertyInfo(Variant::INT, "max_collisions"), "set_max_collisions", "get_max_collisions");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "collide_separation_ray"), "set_collide_separation_ray_enabled", "is_collide_separation_ray_enabled");
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, "recovery_as_collision"), "set_recovery_as_collision_enabled", "is_recovery_as_collision_enabled");
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "filter_bodies", PROPERTY_HINT_ARRAY_TYPE, "RID"), "set_filter_bodies", "get_filter_bodies");
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "filter_objects"), "set_filter_objects", "get_filter_objects");

#ifndef DISABLE_DEPRECATED
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "exclude_bodies", PROPERTY_HINT_ARRAY_TYPE, "RID"), "set_exclude_bodies", "get_exclude_bodies");
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "exclude_objects"), "set_exclude_objects", "get_exclude_objects");
#endif // !DISABLE_DEPRECATED
}
