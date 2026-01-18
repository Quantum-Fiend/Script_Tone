#ifndef POLY_ENVELOPE_H
#define POLY_ENVELOPE_H

#include "poly_dsp.h"

typedef enum {
    POLY_ENV_IDLE,
    POLY_ENV_ATTACK,
    POLY_ENV_DECAY,
    POLY_ENV_SUSTAIN,
    POLY_ENV_RELEASE
} poly_env_stage_t;

typedef struct {
    poly_dsp_node_t node;
    
    // Params (in seconds except Sustain which is level [0, 1])
    float attack_time;
    float decay_time;
    float sustain_level;
    float release_time;
    
    // State
    poly_env_stage_t stage;
    float current_level;
    float sample_rate;
    float multiplier; // Calculated per stage
    float target;     // Calculated per stage
    
    bool gate; // Gate input state
} poly_envelope_t;

poly_result_t poly_envelope_init(poly_envelope_t* env, poly_sample_t sample_rate);
void poly_envelope_set_adsr(poly_envelope_t* env, float a, float d, float s, float r);
void poly_envelope_gate(poly_envelope_t* env, bool gate);
void poly_envelope_process(
    poly_dsp_node_t* node,
    const poly_sample_t** inputs,
    poly_sample_t** outputs,
    poly_uint_t frames
);

#endif // POLY_ENVELOPE_H
