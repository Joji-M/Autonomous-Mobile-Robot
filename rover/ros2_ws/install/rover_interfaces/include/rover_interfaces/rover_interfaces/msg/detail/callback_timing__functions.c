// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from rover_interfaces:msg/CallbackTiming.idl
// generated code does not contain a copyright notice
#include "rover_interfaces/msg/detail/callback_timing__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
rover_interfaces__msg__CallbackTiming__init(rover_interfaces__msg__CallbackTiming * msg)
{
  if (!msg) {
    return false;
  }
  // imu_max_us
  // control_max_us
  // encoder_max_us
  // wheel_state_max_us
  // spin_max_us
  return true;
}

void
rover_interfaces__msg__CallbackTiming__fini(rover_interfaces__msg__CallbackTiming * msg)
{
  if (!msg) {
    return;
  }
  // imu_max_us
  // control_max_us
  // encoder_max_us
  // wheel_state_max_us
  // spin_max_us
}

bool
rover_interfaces__msg__CallbackTiming__are_equal(const rover_interfaces__msg__CallbackTiming * lhs, const rover_interfaces__msg__CallbackTiming * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // imu_max_us
  if (lhs->imu_max_us != rhs->imu_max_us) {
    return false;
  }
  // control_max_us
  if (lhs->control_max_us != rhs->control_max_us) {
    return false;
  }
  // encoder_max_us
  if (lhs->encoder_max_us != rhs->encoder_max_us) {
    return false;
  }
  // wheel_state_max_us
  if (lhs->wheel_state_max_us != rhs->wheel_state_max_us) {
    return false;
  }
  // spin_max_us
  if (lhs->spin_max_us != rhs->spin_max_us) {
    return false;
  }
  return true;
}

bool
rover_interfaces__msg__CallbackTiming__copy(
  const rover_interfaces__msg__CallbackTiming * input,
  rover_interfaces__msg__CallbackTiming * output)
{
  if (!input || !output) {
    return false;
  }
  // imu_max_us
  output->imu_max_us = input->imu_max_us;
  // control_max_us
  output->control_max_us = input->control_max_us;
  // encoder_max_us
  output->encoder_max_us = input->encoder_max_us;
  // wheel_state_max_us
  output->wheel_state_max_us = input->wheel_state_max_us;
  // spin_max_us
  output->spin_max_us = input->spin_max_us;
  return true;
}

rover_interfaces__msg__CallbackTiming *
rover_interfaces__msg__CallbackTiming__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rover_interfaces__msg__CallbackTiming * msg = (rover_interfaces__msg__CallbackTiming *)allocator.allocate(sizeof(rover_interfaces__msg__CallbackTiming), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(rover_interfaces__msg__CallbackTiming));
  bool success = rover_interfaces__msg__CallbackTiming__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
rover_interfaces__msg__CallbackTiming__destroy(rover_interfaces__msg__CallbackTiming * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    rover_interfaces__msg__CallbackTiming__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
rover_interfaces__msg__CallbackTiming__Sequence__init(rover_interfaces__msg__CallbackTiming__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rover_interfaces__msg__CallbackTiming * data = NULL;

  if (size) {
    if (size > SIZE_MAX / sizeof(rover_interfaces__msg__CallbackTiming)) {
      return false;
    }
    data = (rover_interfaces__msg__CallbackTiming *)allocator.zero_allocate(size, sizeof(rover_interfaces__msg__CallbackTiming), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = rover_interfaces__msg__CallbackTiming__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        rover_interfaces__msg__CallbackTiming__fini(&data[i - 1]);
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
rover_interfaces__msg__CallbackTiming__Sequence__fini(rover_interfaces__msg__CallbackTiming__Sequence * array)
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
      rover_interfaces__msg__CallbackTiming__fini(&array->data[i]);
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

rover_interfaces__msg__CallbackTiming__Sequence *
rover_interfaces__msg__CallbackTiming__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rover_interfaces__msg__CallbackTiming__Sequence * array = (rover_interfaces__msg__CallbackTiming__Sequence *)allocator.allocate(sizeof(rover_interfaces__msg__CallbackTiming__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = rover_interfaces__msg__CallbackTiming__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
rover_interfaces__msg__CallbackTiming__Sequence__destroy(rover_interfaces__msg__CallbackTiming__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    rover_interfaces__msg__CallbackTiming__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
rover_interfaces__msg__CallbackTiming__Sequence__are_equal(const rover_interfaces__msg__CallbackTiming__Sequence * lhs, const rover_interfaces__msg__CallbackTiming__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!rover_interfaces__msg__CallbackTiming__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
rover_interfaces__msg__CallbackTiming__Sequence__copy(
  const rover_interfaces__msg__CallbackTiming__Sequence * input,
  rover_interfaces__msg__CallbackTiming__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    if (input->size > SIZE_MAX / sizeof(rover_interfaces__msg__CallbackTiming)) {
      return false;
    }
    const size_t allocation_size =
      input->size * sizeof(rover_interfaces__msg__CallbackTiming);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    rover_interfaces__msg__CallbackTiming * data =
      (rover_interfaces__msg__CallbackTiming *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!rover_interfaces__msg__CallbackTiming__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          rover_interfaces__msg__CallbackTiming__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!rover_interfaces__msg__CallbackTiming__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
