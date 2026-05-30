#include "pid.h"

void pid_init(PID *pid, double kp, double ki, double kd)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->integral = 0.0;
    pid->prev_error = 0.0;
}

double pid_update(PID *pid, double setpoint, double measurement, double dt)
{
    double error = setpoint - measurement;

    pid->integral += error * dt;

    double derivative = (error - pid->prev_error) / dt;

    pid->prev_error = error;

    return (pid->kp * error) +
           (pid->ki * pid->integral) +
           (pid->kd * derivative);
}


















// double pid_update(PID *pid, double setpoint, double measurement, double dt)
// {
//     double error = setpoint - measurement;

//     pid->integral += error * dt;

//     double derivative = (error - pid->prev_error) / dt;

//     pid->prev_error = error;

//     return pid->kp*error + pid->ki*pid->integral + pid->kd*derivative;
// }







// #include "pid.h"

// double pid_update(PID *pid, double setpoint, double measurement, double dt)
// {
//     double error = setpoint - measurement;

//     pid->integral += error * dt;

//     double derivative = (error - pid->prev_error) / dt;

//     pid->prev_error = error;

//     return pid->kp * error +
//            pid->ki * pid->integral +
//            pid->kd * derivative;
// }