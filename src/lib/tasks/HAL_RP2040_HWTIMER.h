//--------------------------------------------------------------------------------------------------
// RP2040 Hardware Timers (Pico SDK)
// Uses the 4 hardware alarms of the RP2040 (Timer 0-3) via high-level add_alarm APIs
// Period comes in 16MHz ticks (OnStep standard), converted to 1us units (RP2040 Timer)

#include "pico/stdlib.h"
#include "hardware/timer.h"

// Conversion: OnStep uses 16MHz ticks (0.0625us). RP2040 uses 1MHz ticks (1us).
// Factor = 16.
#define TIMER_RATE_MHZ          1.0
#define TIMER_RATE_16MHZ_TICKS  16.0

#if defined(TASKS_HWTIMER1_ENABLE) || defined(TASKS_HWTIMER2_ENABLE) || defined(TASKS_HWTIMER3_ENABLE) || defined(TASKS_HWTIMER4_ENABLE)
  
  volatile int32_t _nextPeriod1 = 1000, _nextPeriod2 = 1000, _nextPeriod3 = 1000, _nextPeriod4 = 1000;
  volatile uint16_t _nextRep1 = 0, _nextRep2 = 0, _nextRep3 = 0, _nextRep4 = 0;

  void HAL_HWTIMER_PREPARE_PERIOD(uint8_t num, unsigned long period) {
    // period is in 16MHz ticks. Convert to us (divide by 16).
    int32_t period_us;
    uint16_t reps = 0;

    if (period != 0 && period <= 2144000000) {
      if (period < 16) period = 16;  // minimum 1us
      double fperiod = (double)period / 16.0;
      
      // Look for a repetition factor if the period is too short? 
      // Actually RP2040 can handle ~10us easily. OnStep might request very short periods.
      // Teensy impl has reps logic to handle periods longer than timer max? 
      // Or to handle very fast interrupts by doing N callbacks per interrupt? 
      // Let's stick to simple division for now, treating "reps" as 1 usually unless period is huge.
      // Wait, Teensy logic: reps = fperiod/4194304 + 1. 4M us = 4s.
      // RP2040 uses 64-bit time, so effectively unlimited duration, reps=1 is fine.
      
      period_us = (int32_t)fperiod;
      if (period_us < 1) period_us = 1;

    } else {
       period_us = 1000; // 1ms default
    }

    noInterrupts();
    switch (num) {
      case 1: _nextPeriod1 = period_us; _nextRep1 = 1; break;
      case 2: _nextPeriod2 = period_us; _nextRep2 = 1; break;
      case 3: _nextPeriod3 = period_us; _nextRep3 = 1; break;
      case 4: _nextPeriod4 = period_us; _nextRep4 = 1; break;
    }
    interrupts();
  }
#else
  void HAL_HWTIMER_PREPARE_PERIOD(uint8_t num, unsigned long period) { (void)(num); (void)(period); }
#endif

// --- TIMER 1 ---
#ifdef TASKS_HWTIMER1_ENABLE
  void (*HAL_HWTIMER1_FUN)() = NULL;
  alarm_id_t _timer1_id = 0;

  int64_t HAL_HWTIMER1_CALLBACK(alarm_id_t id, void *user_data) {
      TASKS_HWTIMER1_PROFILER_PREFIX;
      if (HAL_HWTIMER1_FUN) HAL_HWTIMER1_FUN();
      // OnStep usually calls SET_PERIOD (which updates _nextPeriod) inside the FUN or after?
      // Check HAL_TEENSY: calls FUN, then SET_PERIOD.
      // But SET_PERIOD is a macro that "updates" the timer object.
      // Here, we just return the new delay.
      TASKS_HWTIMER1_PROFILER_SUFFIX;
      return (int64_t)_nextPeriod1; // Reschedule after N us
  }

  bool HAL_HWTIMER1_INIT(uint8_t priority) {
      // Priority not directly settable on alarm pool easily without custom pool, 
      // but default is decent.
      _timer1_id = add_alarm_in_us(_nextPeriod1, HAL_HWTIMER1_CALLBACK, NULL, true);
      return (_timer1_id > 0);
  }

  void HAL_HWTIMER1_DONE() {
      if (_timer1_id) cancel_alarm(_timer1_id);
      HAL_HWTIMER1_FUN = NULL;
  }
  
  #define HAL_HWTIMER1_SET_PERIOD() {} // Nothing needed, callback reads volatile _nextPeriod1
#endif

// --- TIMER 2 ---
#ifdef TASKS_HWTIMER2_ENABLE
  void (*HAL_HWTIMER2_FUN)() = NULL;
  alarm_id_t _timer2_id = 0;

  int64_t HAL_HWTIMER2_CALLBACK(alarm_id_t id, void *user_data) {
      TASKS_HWTIMER2_PROFILER_PREFIX;
      if (HAL_HWTIMER2_FUN) HAL_HWTIMER2_FUN();
      TASKS_HWTIMER2_PROFILER_SUFFIX;
      return (int64_t)_nextPeriod2; 
  }

  bool HAL_HWTIMER2_INIT(uint8_t priority) {
      _timer2_id = add_alarm_in_us(_nextPeriod2, HAL_HWTIMER2_CALLBACK, NULL, true);
      return (_timer2_id > 0);
  }

  void HAL_HWTIMER2_DONE() {
      if (_timer2_id) cancel_alarm(_timer2_id);
      HAL_HWTIMER2_FUN = NULL;
  }
  
  #define HAL_HWTIMER2_SET_PERIOD() {}
#endif

// --- TIMER 3 ---
#ifdef TASKS_HWTIMER3_ENABLE
  void (*HAL_HWTIMER3_FUN)() = NULL;
  alarm_id_t _timer3_id = 0;

  int64_t HAL_HWTIMER3_CALLBACK(alarm_id_t id, void *user_data) {
      TASKS_HWTIMER3_PROFILER_PREFIX;
      if (HAL_HWTIMER3_FUN) HAL_HWTIMER3_FUN();
      TASKS_HWTIMER3_PROFILER_SUFFIX;
      return (int64_t)_nextPeriod3; 
  }

  bool HAL_HWTIMER3_INIT(uint8_t priority) {
      _timer3_id = add_alarm_in_us(_nextPeriod3, HAL_HWTIMER3_CALLBACK, NULL, true);
      return (_timer3_id > 0);
  }

  void HAL_HWTIMER3_DONE() {
      if (_timer3_id) cancel_alarm(_timer3_id);
      HAL_HWTIMER3_FUN = NULL;
  }
  
  #define HAL_HWTIMER3_SET_PERIOD() {}
#endif

// --- TIMER 4 ---
#ifdef TASKS_HWTIMER4_ENABLE
  void (*HAL_HWTIMER4_FUN)() = NULL;
  alarm_id_t _timer4_id = 0;

  int64_t HAL_HWTIMER4_CALLBACK(alarm_id_t id, void *user_data) {
      TASKS_HWTIMER4_PROFILER_PREFIX;
      if (HAL_HWTIMER4_FUN) HAL_HWTIMER4_FUN();
      TASKS_HWTIMER4_PROFILER_SUFFIX;
      return (int64_t)_nextPeriod4; 
  }

  bool HAL_HWTIMER4_INIT(uint8_t priority) {
      _timer4_id = add_alarm_in_us(_nextPeriod4, HAL_HWTIMER4_CALLBACK, NULL, true);
      return (_timer4_id > 0);
  }

  void HAL_HWTIMER4_DONE() {
      if (_timer4_id) cancel_alarm(_timer4_id);
      HAL_HWTIMER4_FUN = NULL;
  }
  
  #define HAL_HWTIMER4_SET_PERIOD() {}
#endif
