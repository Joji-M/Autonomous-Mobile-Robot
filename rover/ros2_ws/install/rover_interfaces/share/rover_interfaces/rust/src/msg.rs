#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to rover_interfaces__msg__WheelEncoders

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::WheelEncoders::default())
  }
}

impl rosidl_runtime_rs::Message for WheelEncoders {
  type RmwMsg = super::msg::rmw::WheelEncoders;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        front_left: msg.front_left,
        front_right: msg.front_right,
        back_left: msg.back_left,
        back_right: msg.back_right,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      front_left: msg.front_left,
      front_right: msg.front_right,
      back_left: msg.back_left,
      back_right: msg.back_right,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      front_left: msg.front_left,
      front_right: msg.front_right,
      back_left: msg.back_left,
      back_right: msg.back_right,
    }
  }
}


// Corresponds to rover_interfaces__msg__WheelControlState
/// WheelControlState.msg
///
/// Wheel order:
/// [0] Front Left
/// [1] Front Right
/// [2] Back Left
/// [3] Back Right

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct WheelControlState {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::Time,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::WheelControlState::default())
  }
}

impl rosidl_runtime_rs::Message for WheelControlState {
  type RmwMsg = super::msg::rmw::WheelControlState;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Owned(msg.stamp)).into_owned(),
        target_velocity: msg.target_velocity,
        measured_velocity: msg.measured_velocity,
        velocity_error: msg.velocity_error,
        pwm: msg.pwm,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.stamp)).into_owned(),
        target_velocity: msg.target_velocity,
        measured_velocity: msg.measured_velocity,
        velocity_error: msg.velocity_error,
        pwm: msg.pwm,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.stamp),
      target_velocity: msg.target_velocity,
      measured_velocity: msg.measured_velocity,
      velocity_error: msg.velocity_error,
      pwm: msg.pwm,
    }
  }
}


// Corresponds to rover_interfaces__msg__CallbackTiming

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::CallbackTiming::default())
  }
}

impl rosidl_runtime_rs::Message for CallbackTiming {
  type RmwMsg = super::msg::rmw::CallbackTiming;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        imu_max_us: msg.imu_max_us,
        control_max_us: msg.control_max_us,
        encoder_max_us: msg.encoder_max_us,
        wheel_state_max_us: msg.wheel_state_max_us,
        spin_max_us: msg.spin_max_us,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      imu_max_us: msg.imu_max_us,
      control_max_us: msg.control_max_us,
      encoder_max_us: msg.encoder_max_us,
      wheel_state_max_us: msg.wheel_state_max_us,
      spin_max_us: msg.spin_max_us,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      imu_max_us: msg.imu_max_us,
      control_max_us: msg.control_max_us,
      encoder_max_us: msg.encoder_max_us,
      wheel_state_max_us: msg.wheel_state_max_us,
      spin_max_us: msg.spin_max_us,
    }
  }
}


