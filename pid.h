#ifndef PID_H
#define PID_H

typedef struct
{
    double kp;
    double ki;
    double kd;

    double integral;
    double prev_error;
} PID;

/* Initialize PID */
void pid_init(PID *pid, double kp, double ki, double kd);

/* Update PID */
double pid_update(PID *pid, double setpoint, double measurement, double dt);

#endif











// #ifndef PID_H
// #define PID_H

// typedef struct {

//     double kp;
//     double ki;
//     double kd;

//     double integral;
//     double prev_error;

// } PID;

// double pid_update(PID *pid,
//                   double setpoint,
//                   double measurement,
//                   double dt);

// #endif