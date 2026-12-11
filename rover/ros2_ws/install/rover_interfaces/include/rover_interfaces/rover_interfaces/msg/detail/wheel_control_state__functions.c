// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from rover_interfaces:msg/WheelControlState.idl
// generated code does not contain a copyright notice
#include "rover_interfaces/msg/detail/wheel_control_state__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__functions.h"

bool
rover_interfaces__msg__WheelControlState__init(rover_interfaces__msg__WheelControlState * msg)
{
  if (!msg) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    rover_interfaces__msg__WheelControlState__fini(msg);
    return false;
  }
  // target_velocity
  // measured_velocity
  // velocity_error
  // pwm
  return true;
}

void
rover_interfaces__msg__WheelControlState__fini(rover_interfaces__msg__WheelControlState * msg)
{
  if (!msg) {
    return;
  }
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
  // target_velocity
  // measured_velocity
  // velocity_error
  // pwm
}

bool
rover_interfaces__msg__WheelControlState__are_equal(const rover_interfaces__msg__WheelControlState * lhs, const rover_interfaces__msg__WheelControlState * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__are_equal(
      &(lhs->stamp), &(rhs->stamp)))
  {
    return false;
  }
  // target_velocity
  for (size_t i = 0; i < 4; ++i) {
    if (lhs->target_velocity[i] != rhs->target_velocity[i]) {
      return false;
    }
  }
  // measured_velocity
  for (size_t i = 0; i < 4; ++i) {
    if (lhs->measured_velocity[i] != rhs->measured_velocity[i]) {
      return false;
    }
  }
  // velocity_error
  for (size_t i = 0; i < 4; ++i) {
    if (lhs->velocity_error[i] != rhs->velocity_error[i]) {
      return false;
    }
  }
  // pwm
  for (size_t i = 0; i < 4; ++i) {
    if (lhs->pwm[i] != rhs->pwm[i]) {
      return false;
    }
  }
  return true;
}

bool
rover_interfaces__msg__WheelControlState__copy(
  const rover_interfaces__msg__WheelControlState * input,
  rover_interfaces__msg__WheelControlState * output)
{
  if (!input || !output) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__copy(
      &(input->stamp), &(output->stamp)))
  {
    return false;
  }
  // target_velocity
  for (size_t i = 0; i < 4; ++i) {
    output->target_velocity[i] = input->target_velocity[i];
  }
  // measured_velocity
  for (size_t i = 0; i < 4; ++i) {
    output->measured_velocity[i] = input->measured_velocity[i];
  }
  // velocity_error
  for (size_t i = 0; i < 4; ++i) {
    output->velocity_error[i] = input->velocity_error[i];
  }
  // pwm
  for (size_t i = 0; i < 4; ++i) {
    output->pwm[i] = input->pwm[i];
  }
  return true;
}

rover_interfaces__msg__WheelControlState *
rover_interfaces__msg__WheelControlState__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rover_interfaces__msg__WheelControlState * msg = (rover_interfaces__msg__WheelControlState *)allocator.allocate(sizeof(rover_interfaces__msg__WheelControlState), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(rover_interfaces__msg__WheelControlState));
  bool success = rover_interfaces__msg__WheelControlState__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
rover_interfaces__msg__WheelControlState__destroy(rover_interfaces__msg__WheelControlState * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    rover_interfaces__msg__WheelControlState__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
rover_interfaces__msg__WheelControlState__Sequence__init(rover_interfaces__msg__WheelControlState__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rover_interfaces__msg__WheelControlState * data = NULL;

  if (size) {
    if (size > SIZE_MAX / sizeof(rover_interfaces__msg__WheelControlState)) {
      return false;
    }
    data = (rover_interfaces__msg__WheelControlState *)allocator.zero_allocate(size, sizeof(rover_interfaces__msg__WheelControlState), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = rover_interfaces__msg__WheelControlState__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        rover_interfaces__msg__WheelControlState__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
rover_interfaces__msg__WheelControlState__Sequence__fini(rover_interfaces__msg__WheelControlState__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      rover_interfaces__msg__WheelControlState__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

rover_interfaces__msg__WheelControlState__Sequence *
rover_interfaces__msg__WheelControlState__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rover_interfaces__msg__WheelControlState__Sequence * array = (rover_interfaces__msg__WheelControlState__Sequence *)allocator.allocate(sizeof(rover_interfaces__msg__WheelControlState__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = rover_interfaces__msg__WheelControlState__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
rover_interfaces__msg__WheelControlState__Sequence__destroy(rover_interfaces__msg__WheelControlState__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    rover_interfaces__msg__WheelControlState__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
rover_interfaces__msg__WheelControlState__Sequence__are_equal(const rover_interfaces__msg__WheelControlState__Sequence * lhs, const rover_interfaces__msg__WheelControlState__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!rover_interfaces__msg__WheelControlState__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
rover_interfaces__msg__WheelControlState__Sequence__copy(
  const rover_interfaces__msg__WheelControlState__Sequence * input,
  rover_interfaces__msg__WheelControlState__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    if (input->size > SIZE_MAX / sizeof(rover_interfaces__msg__WheelControlState)) {
      return false;
    }
    const size_t allocation_size =
      input->size * sizeof(rover_interfaces__msg__WheelControlState);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    rover_interfaces__msg__WheelControlState * data =
      (rover_interfaces__msg__WheelControlState *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!rover_interfaces__msg__WheelControlState__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          rover_interfaces__msg__WheelControlState__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!rover_interfaces__msg__WheelControlState__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
