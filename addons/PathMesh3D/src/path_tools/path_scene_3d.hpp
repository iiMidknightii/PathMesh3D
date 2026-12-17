#pragma once

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/geometry_instance3d.hpp>

#include "path_tool_3d.hpp"

namespace godot {

class PathScene3D : public Node3D, public PathTool3D<PathScene3D> {
    GDCLASS(PathScene3D, Node3D)

public:
    enum Distribution {
        DISTRIBUTE_BY_COUNT = 0,
        DISTRIBUTE_BY_DISTANCE = 1,
        DISTRIBUTE_MAX = 2,
    };
    enum Rotation {
        ROTATE_FIXED = 0,
        ROTATE_PATH = 1,
        ROTATE_RANDOM = 2,
        ROTATE_MAX = 3,
    };
    enum Alignment {
        ALIGN_FROM_START = 0,
        ALIGN_CENTERED = 1,
        ALIGN_FROM_END = 2,
        ALIGN_MAX = 3,
    };

    void set_scene(const Ref<PackedScene> &p_scene);
    Ref<PackedScene> get_scene() const;

    void set_distribution(Distribution p_distribution);
    Distribution get_distribution() const;

    void set_alignment(Alignment p_alignment);
    Alignment get_alignment() const;

    void set_count(uint64_t p_count);
    uint64_t get_count() const;

    void set_distance(double p_distance);
    double get_distance() const;

    void set_scene_rotation_mode(Rotation p_rotation_mode);
    Rotation get_scene_rotation_mode() const;

    void set_scene_rotation(const Vector3 &p_rotation);
    Vector3 get_scene_rotation() const;

    void set_sample_cubic(bool p_cubic);
    bool get_sample_cubic() const;

    TypedArray<Node3D> bake_instances();

    PackedStringArray _get_configuration_warnings() const override;

    ~PathScene3D() override;

protected:
    static void _bind_methods();
    void _validate_property(PropertyInfo &property) const;
    void _notification(int p_what);

    virtual void _rebuild_mesh() override final;

private:
    Ref<PackedScene> scene;
    Distribution distribution = DISTRIBUTE_BY_COUNT;
    Alignment alignment = ALIGN_FROM_START;
    uint64_t count = 1;
    double distance = 1.0;
    Rotation scene_rotation_mode = ROTATE_PATH;
    Vector3 scene_rotation = Vector3();
    bool sample_cubic = false;

    LocalVector<Node3D *> instances;

    void _on_scene_changed();
    AABB _get_scene_aabb(Node3D *p_root, bool &r_has_geometry) const;

};

}

VARIANT_ENUM_CAST(PathScene3D::RelativeTransform)
VARIANT_ENUM_CAST(PathScene3D::Distribution)
VARIANT_ENUM_CAST(PathScene3D::Rotation)
VARIANT_ENUM_CAST(PathScene3D::Alignment)