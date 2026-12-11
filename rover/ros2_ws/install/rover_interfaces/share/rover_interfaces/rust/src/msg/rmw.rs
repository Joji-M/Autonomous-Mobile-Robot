#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "rover_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rover_interfaces__msg__WheelEncoders() -> *const std::ffi::c_void;
}

#[link(name = "rover_interfaces__rosidl_generator_c")]
extern "C" {
    fn rover_interfaces__msg__WheelEncoders__init(msg: *mut WheelEncoders) -> bool;
    fn rover_interfaces__msg__WheelEncoders__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<WheelEncoders>, size: usize) -> bool;
    fn rover_interfaces__msg__WheelEncoders__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<WheelEncoders>);
    fn rover_interfaces__msg__WheelEncoders__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<WheelEncoders>, out_seq: *mut rosidl_runtime_rs::Sequence<WheelEncoders>) -> bool;
}

// Corresponds to rover_interfaces__msg__WheelEncoders
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct WheelEncoders {

    // This member is not documented.
    #[allow(missing_docs)]
    pub front_left: i32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub front_right: i32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub back_left: i32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub back_right: i32,

}



impl Default for WheelEncoders {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rover_interfaces__msg__WheelEncoders__init(&mut msg as *mut _) {
        panic!("Call to rover_interfaces__msg__WheelEncoders__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for WheelEncoders {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rover_interfaces__msg__WheelEncoders__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rover_interfaces__msg__WheelEncoders__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rover_interfaces__msg__WheelEncoders__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for WheelEncoders {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for WheelEncoders where Self: Sized {
  const TYPE_NAME: &'static str = "rover_interfaces/msg/WheelEncoders";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rover_interfaces__msg__WheelEncoders() }
  }
}


#[link(name = "rover_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rover_interfaces__msg__WheelControlState() -> *const std::ffi::c_void;
}

#[link(name = "rover_interfaces__rosidl_generator_c")]
extern "C" {
    fn rover_interfaces__msg__WheelControlState__init(msg: *mut WheelControlState) -> bool;
    fn rover_interfaces__msg__WheelControlState__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<WheelControlState>, size: usize) -> bool;
    fn rover_interfaces__msg__WheelControlState__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<WheelControlState>);
    fn rover_interfaces__msg__WheelControlState__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<WheelControlState>, out_seq: *mut rosidl_runtime_rs::Sequence<WheelControlState>) -> bool;
}

// Corresponds to rover_interfaces__msg__WheelControlState
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// WheelControlState.msg
///
/// Wheel order:
/// [0] Front Left
/// [1] Front Right
/// [2] Back Left
/// [3] Back Right

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct WheelControlState {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::rmw::Time,

    /// rad/s
    pub target_velocity: [f32; 4],

    /// rad/s
    pub measured_velocity: [f32; 4],

    /// rad/s
    pub velocity_error: [f32; 4],

    /// -255 to 255
    pub pwm: [i16; 4],

}



impl Default for WheelControlState {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rover_interfaces__msg__WheelControlState__init(&mut msg as *mut _) {
        panic!("Call to rover_interfaces__msg__WheelControlState__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for WheelControlState {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rover_interfaces__msg__WheelControlState__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rover_interfaces__msg__WheelControlState__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rover_interfaces__msg__WheelControlState__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for WheelControlState {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for WheelControlState where Self: Sized {
  const TYPE_NAME: &'static str = "rover_interfaces/msg/WheelControlState";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rover_interfaces__msg__WheelControlState() }
  }
}


#[link(name = "rover_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__rover_interfaces__msg__CallbackTiming() -> *const std::ffi::c_void;
}

#[link(name = "rover_interfaces__rosidl_generator_c")]
extern "C" {
    fn rover_interfaces__msg__CallbackTiming__init(msg: *mut CallbackTiming) -> bool;
    fn rover_interfaces__msg__CallbackTiming__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<CallbackTiming>, size: usize) -> bool;
    fn rover_interfaces__msg__CallbackTiming__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<CallbackTiming>);
    fn rover_interfaces__msg__CallbackTiming__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<CallbackTiming>, out_seq: *mut rosidl_runtime_rs::Sequence<CallbackTiming>) -> bool;
}

// Corresponds to rover_interfaces__msg__CallbackTiming
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct CallbackTiming {

    // This member is not documented.
    #[allow(missing_docs)]
    pub imu_max_us: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub control_max_us: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub encoder_max_us: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub wheel_state_max_us: u32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub spin_max_us: u32,

}



impl Default for CallbackTiming {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !rover_interfaces__msg__CallbackTiming__init(&mut msg as *mut _) {
        panic!("Call to rover_interfaces__msg__CallbackTiming__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for CallbackTiming {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rover_interfaces__msg__CallbackTiming__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rover_interfaces__msg__CallbackTiming__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { rover_interfaces__msg__CallbackTiming__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for CallbackTiming {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for CallbackTiming where Self: Sized {
  const TYPE_NAME: &'static str = "rover_interfaces/msg/CallbackTiming";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__rover_interfaces__msg__CallbackTiming() }
  }
}


