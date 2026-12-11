// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from rover_interfaces:msg/CallbackTiming.idl
// generated code does not contain a copyright notice

#include "rover_interfaces/msg/detail/callback_timing__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_rover_interfaces
const rosidl_type_hash_t *
rover_interfaces__msg__CallbackTiming__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x54, 0x78, 0x9c, 0x3c, 0xde, 0x40, 0xc6, 0x72,
      0xab, 0xb2, 0x54, 0x3a, 0x9b, 0x1b, 0x43, 0xe6,
      0x14, 0x05, 0x1f, 0x28, 0xee, 0xd3, 0x21, 0x87,
      0xad, 0x04, 0xe5, 0x57, 0x86, 0xeb, 0x33, 0x65,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char rover_interfaces__msg__CallbackTiming__TYPE_NAME[] = "rover_interfaces/msg/CallbackTiming";

// Define type names, field names, and default values
static char rover_interfaces__msg__CallbackTiming__FIELD_NAME__imu_max_us[] = "imu_max_us";
static char rover_interfaces__msg__CallbackTiming__FIELD_NAME__control_max_us[] = "control_max_us";
static char rover_interfaces__msg__CallbackTiming__FIELD_NAME__encoder_max_us[] = "encoder_max_us";
static char rover_interfaces__msg__CallbackTiming__FIELD_NAME__wheel_state_max_us[] = "wheel_state_max_us";
static char rover_interfaces__msg__CallbackTiming__FIELD_NAME__spin_max_us[] = "spin_max_us";

static rosidl_runtime_c__type_description__Field rover_interfaces__msg__CallbackTiming__FIELDS[] = {
  {
    {rover_interfaces__msg__CallbackTiming__FIELD_NAME__imu_max_us, 10, 10},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__CallbackTiming__FIELD_NAME__control_max_us, 14, 14},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__CallbackTiming__FIELD_NAME__encoder_max_us, 14, 14},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__CallbackTiming__FIELD_NAME__wheel_state_max_us, 18, 18},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {rover_interfaces__msg__CallbackTiming__FIELD_NAME__spin_max_us, 11, 11},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_UINT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
rover_interfaces__msg__CallbackTiming__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {rover_interfaces__msg__CallbackTiming__TYPE_NAME, 35, 35},
      {rover_interfaces__msg__CallbackTiming__FIELDS, 5, 5},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "uint32 imu_max_us\n"
  "uint32 control_max_us\n"
  "uint32 encoder_max_us\n"
  "uint32 wheel_state_max_us\n"
  "uint32 spin_max_us";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
rover_interfaces__msg__CallbackTiming__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {rover_interfaces__msg__CallbackTiming__TYPE_NAME, 35, 35},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 106, 106},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
rover_interfaces__msg__CallbackTiming__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *rover_interfaces__msg__CallbackTiming__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
