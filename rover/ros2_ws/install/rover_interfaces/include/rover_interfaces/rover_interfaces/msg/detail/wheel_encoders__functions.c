// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from rover_interfaces:msg/WheelEncoders.idl
// generated code does not contain a copyright notice
#include "rover_interfaces/msg/detail/wheel_encoders__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
rover_interfaces__msg__WheelEncoders__init(rover_interfaces__msg__WheelEncoders * msg)
{
  if (!msg) {
    return false;
  }
  // front_left
  // front_right
  // back_left
  // back_right
  return true;
}

void
rover_interfaces__msg__WheelEncoders__fini(rover_interfaces__msg__WheelEncoders * msg)
{
  if (!msg) {
    return;
  }
  // front_left
  // front_right
  // back_left
  // back_right
}

bool
rover_interfaces__msg__WheelEncoders__are_equal(const rover_interfaces__msg__WheelEncoders * lhs, const rover_interfaces__msg__WheelEncoders * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // front_left
  if (lhs->front_left != rhs->front_left) {
    return false;
  }
  // front_right
  if (lhs->front_right != rhs->front_right) {
    return false;
  }
  // back_left
  if (lhs->back_left != rhs->back_left) {
    return false;
  }
  // back_right
  if (lhs->back_right != rhs->back_right) {
    return false;
  }
  return true;
}

bool
rover_interfaces__msg__WheelEncoders__copy(
  const rover_interfaces__msg__WheelEncoders * input,
  rover_interfaces__msg__WheelEncoders * output)
{
  if (!input || !output) {
    return false;
  }
  // front_left
  output->front_left = input->front_left;
  // front_right
  output->front_right = input->front_right;
  // back_left
  output->back_left = input->back_left;
  // back_right
  output->back_right = input->back_right;
  return true;
}

rover_interfaces__msg__WheelEncoders *
rover_interfaces__msg__WheelEncoders__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rover_interfaces__msg__WheelEncoders * msg = (rover_interfaces__msg__WheelEncoders *)allocator.allocate(sizeof(rover_interfaces__msg__WheelEncoders), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(rover_interfaces__msg__WheelEncoders));
  bool success = rover_interfaces__msg__WheelEncoders__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
rover_interfaces__msg__WheelEncoders__destroy(rover_interfaces__msg__WheelEncoders * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    rover_interfaces__msg__WheelEncoders__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
rover_interfaces__msg__WheelEncoders__Sequence__init(rover_interfaces__msg__WheelEncoders__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rover_interfaces__msg__WheelEncoders * data = NULL;

  if (size) {
    if (size > SIZE_MAX / sizeof(rover_interfaces__msg__WheelEncoders)) {
      return false;
    }
    data = (rover_interfaces__msg__WheelEncoders *)allocator.zero_allocate(size, sizeof(rover_interfaces__msg__WheelEncoders), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = rover_interfaces__msg__WheelEncoders__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        rover_interfaces__msg__WheelEncoders__fini(&data[i - 1]);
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
rover_interfaces__msg__WheelEncoders__Sequence__fini(rover_interfaces__msg__WheelEncoders__Sequence * array)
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
      rover_interfaces__msg__WheelEncoders__fini(&array->data[i]);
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

rover_interfaces__msg__WheelEncoders__Sequence *
rover_interfaces__msg__WheelEncoders__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rover_interfaces__msg__WheelEncoders__Sequence * array = (rover_interfaces__msg__WheelEncoders__Sequence *)allocator.allocate(sizeof(rover_interfaces__msg__WheelEncoders__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = rover_interfaces__msg__WheelEncoders__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
rover_interfaces__msg__WheelEncoders__Sequence__destroy(rover_interfaces__msg__WheelEncoders__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    rover_interfaces__msg__WheelEncoders__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
rover_interfaces__msg__WheelEncoders__Sequence__are_equal(const rover_interfaces__msg__WheelEncoders__Sequence * lhs, const rover_interfaces__msg__WheelEncoders__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!rover_interfaces__msg__WheelEncoders__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
rover_interfaces__msg__WheelEncoders__Sequence__copy(
  const rover_interfaces__msg__WheelEncoders__Sequence * input,
  rover_interfaces__msg__WheelEncoders__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    if (input->size > SIZE_MAX / sizeof(rover_interfaces__msg__WheelEncoders)) {
      return false;
    }
    const size_t allocation_size =
      input->size * sizeof(rover_interfaces__msg__WheelEncoders);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    rover_interfaces__msg__WheelEncoders * data =
      (rover_interfaces__msg__WheelEncoders *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!rover_interfaces__msg__WheelEncoders__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          rover_interfaces__msg__WheelEncoders__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!rover_interfaces__msg__WheelEncoders__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
