// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from rover_interfaces:msg/WheelEncoders.idl
// generated code does not contain a copyright notice

#include "rover_interfaces/msg/detail/wheel_encoders__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_rover_interfaces
const rosidl_type_hash_t *
rover_interfaces__msg__WheelEncoders__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x23, 0x3c, 0x3f, 0x70, 0xa6, 0xbd, 0x3e, 0xbf,
      0x4a, 0xb6, 0xaf, 0x84, 0x0a, 0xce, 0x33, 0xbc,
      0xad, 0x93, 0x0c, 0x6a, 0x2e, 0xcc, 0x27, 0x0d,
      0xcb, 0x5e, 0x01, 0x75, 0xf2, 0xa5, 0x91, 0x33,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char rover_interfaces__msg__WheelEncoders__TYPE_NAME[] = "rover_interfaces/msg/WheelEncoders";

// Define type names, field names, and default values
static char rover_interfaces__msg__WheelEncoders__FIELD_NAME__front_left[] = "front_left";
static char rover_interfaces__msg__WheelEncoders__FIELD_NAME__front_right[] = "front_right";
static char rover_interfaces__msg__WheelEncoders__FIELD_NAME__back_left[] = "back_left";
static char rover_interfaces__msg__WheelEncoders__FIELD_NAME__back_right[] = "back_right";

static rosidl_runtime_c__type_description__Field rover_interfaces__msg__WheelEncoders__FIELDS[] = {
  {
    {rover_interfaces__msg__WheelEncoders__FIELD_NAME__front_left, 10, 10},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__WheelEncoders__FIELD_NAME__front_right, 11, 11},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__WheelEncoders__FIELD_NAME__back_left, 9, 9},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__WheelEncoders__FIELD_NAME__back_right, 10, 10},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
rover_interfaces__msg__WheelEncoders__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {rover_interfaces__msg__WheelEncoders__TYPE_NAME, 34, 34},
      {rover_interfaces__msg__WheelEncoders__FIELDS, 4, 4},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "int32 front_left\n"
  "int32 front_right\n"
  "int32 back_left\n"
  "int32 back_right\n"
  "\n"
  "\n"
  " ";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
rover_interfaces__msg__WheelEncoders__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {rover_interfaces__msg__WheelEncoders__TYPE_NAME, 34, 34},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 71, 71},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
rover_interfaces__msg__WheelEncoders__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *rover_interfaces__msg__WheelEncoders__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
