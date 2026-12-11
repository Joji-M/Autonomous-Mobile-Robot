// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from rover_interfaces:msg/WheelControlState.idl
// generated code does not contain a copyright notice

#include "rover_interfaces/msg/detail/wheel_control_state__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_rover_interfaces
const rosidl_type_hash_t *
rover_interfaces__msg__WheelControlState__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xb7, 0xf2, 0xf2, 0x52, 0x9e, 0xcc, 0x55, 0xc2,
      0xcc, 0x60, 0x1a, 0x69, 0x32, 0x91, 0xfa, 0xfc,
      0xa4, 0xfe, 0xb7, 0xe3, 0xdf, 0xd2, 0x20, 0x32,
      0x53, 0x6f, 0xc8, 0x92, 0x96, 0xcd, 0x37, 0x71,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types
#include "builtin_interfaces/msg/detail/time__functions.h"

// Hashes for external referenced types
#ifndef NDEBUG
static const rosidl_type_hash_t builtin_interfaces__msg__Time__EXPECTED_HASH = {1, {
    0xb1, 0x06, 0x23, 0x5e, 0x25, 0xa4, 0xc5, 0xed,
    0x35, 0x09, 0x8a, 0xa0, 0xa6, 0x1a, 0x3e, 0xe9,
    0xc9, 0xb1, 0x8d, 0x19, 0x7f, 0x39, 0x8b, 0x0e,
    0x42, 0x06, 0xce, 0xa9, 0xac, 0xf9, 0xc1, 0x97,
  }};
#endif

static char rover_interfaces__msg__WheelControlState__TYPE_NAME[] = "rover_interfaces/msg/WheelControlState";
static char builtin_interfaces__msg__Time__TYPE_NAME[] = "builtin_interfaces/msg/Time";

// Define type names, field names, and default values
static char rover_interfaces__msg__WheelControlState__FIELD_NAME__stamp[] = "stamp";
static char rover_interfaces__msg__WheelControlState__FIELD_NAME__target_velocity[] = "target_velocity";
static char rover_interfaces__msg__WheelControlState__FIELD_NAME__measured_velocity[] = "measured_velocity";
static char rover_interfaces__msg__WheelControlState__FIELD_NAME__velocity_error[] = "velocity_error";
static char rover_interfaces__msg__WheelControlState__FIELD_NAME__pwm[] = "pwm";

static rosidl_runtime_c__type_description__Field rover_interfaces__msg__WheelControlState__FIELDS[] = {
  {
    {rover_interfaces__msg__WheelControlState__FIELD_NAME__stamp, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_NESTED_TYPE,
      0,
      0,
      {builtin_interfaces__msg__Time__TYPE_NAME, 27, 27},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__WheelControlState__FIELD_NAME__target_velocity, 15, 15},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT_ARRAY,
      4,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__WheelControlState__FIELD_NAME__measured_velocity, 17, 17},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT_ARRAY,
      4,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__WheelControlState__FIELD_NAME__velocity_error, 14, 14},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT_ARRAY,
      4,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__WheelControlState__FIELD_NAME__pwm, 3, 3},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT16_ARRAY,
      4,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

static rosidl_runtime_c__type_description__IndividualTypeDescription rover_interfaces__msg__WheelControlState__REFERENCED_TYPE_DESCRIPTIONS[] = {
  {
    {builtin_interfaces__msg__Time__TYPE_NAME, 27, 27},
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
rover_interfaces__msg__WheelControlState__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {rover_interfaces__msg__WheelControlState__TYPE_NAME, 38, 38},
      {rover_interfaces__msg__WheelControlState__FIELDS, 5, 5},
    },
    {rover_interfaces__msg__WheelControlState__REFERENCED_TYPE_DESCRIPTIONS, 1, 1},
  };
  if (!constructed) {
    assert(0 == memcmp(&builtin_interfaces__msg__Time__EXPECTED_HASH, builtin_interfaces__msg__Time__get_type_hash(NULL), sizeof(rosidl_type_hash_t)));
    description.referenced_type_descriptions.data[0].fields = builtin_interfaces__msg__Time__get_type_description(NULL)->type_description.fields;
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "# WheelControlState.msg\n"
  "#\n"
  "# Wheel order:\n"
  "# [0] Front Left\n"
  "# [1] Front Right\n"
  "# [2] Back Left\n"
  "# [3] Back Right\n"
  "\n"
  "builtin_interfaces/Time stamp\n"
  "\n"
  "float32[4] target_velocity      # rad/s\n"
  "float32[4] measured_velocity    # rad/s\n"
  "float32[4] velocity_error       # rad/s\n"
  "int16[4] pwm                    # -255 to 255";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
rover_interfaces__msg__WheelControlState__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {rover_interfaces__msg__WheelControlState__TYPE_NAME, 38, 38},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 306, 306},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
rover_interfaces__msg__WheelControlState__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[2];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 2, 2};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *rover_interfaces__msg__WheelControlState__get_individual_type_description_source(NULL),
    sources[1] = *builtin_interfaces__msg__Time__get_individual_type_description_source(NULL);
    constructed = true;
  }
  return &source_sequence;
}
