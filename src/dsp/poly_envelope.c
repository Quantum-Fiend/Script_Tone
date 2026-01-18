#include "poly_envelope.h"
#include <math.h>

poly_result_t poly_envelope_init(poly_envelope_t* env, poly_sample_t sample_rate) {
    if (!env || sample_rate <= 0) return POLY_ERR_INVALID_ARGS;

    env->node.process = poly_envelope_process;
    env->node.num_inputs = 0; // Usually triggered by gate parameter, not audio input for this simple version
    env->node.num_outputs = 1;
    env->node.internal_state = env;

    env->sample_rate = sample_rate;
    env->stage = POLY_ENV_IDLE;
    env->current_level = 0.0f;
    env->gate = false;

    // Default ADSR
    poly_envelope_set_adsr(env, 0.1f, 0.1f, 0.7f, 0.3f);

    return POLY_OK;
}

void poly_envelope_set_adsr(poly_envelope_t* env, float a, float d, float s, float r) {
    if (!env) return;
    env->attack_time = a;
    env->decay_time = d;
    env->sustain_level = s;
    env->release_time = r;
}

void poly_envelope_gate(poly_envelope_t* env, bool gate) {
    if (!env) return;
    
    if (gate && !env->gate) {
        // Note On
        env->stage = POLY_ENV_ATTACK;
        env->gate = true;
    } else if (!gate && env->gate) {
        // Note Off
        env->stage = POLY_ENV_RELEASE;
        env->gate = false;
    }
}

void poly_envelope_process(
    poly_dsp_node_t* node,
    const poly_sample_t** inputs,
    poly_sample_t** outputs,
    poly_uint_t frames
) {
    poly_envelope_t* env = (poly_envelope_t*)node->internal_state;
    poly_sample_t* out = outputs[0];
    
    // Rates (Linear increments per sample) -> 1.0 / (time * rate)
    float attack_rate = 1.0f / (env->attack_time * env->sample_rate);
    float decay_rate = 1.0f / (env->decay_time * env->sample_rate);
    float release_rate = 1.0f / (env->release_time * env->sample_rate);

    for (poly_uint_t i = 0; i < frames; ++i) {
        switch (env->stage) {
            case POLY_ENV_IDLE:
                env->current_level = 0.0f;
                break;
            case POLY_ENV_ATTACK:
                env->current_level += attack_rate;
                if (env->current_level >= 1.0f) {
                    env->current_level = 1.0f;
                    env->stage = POLY_ENV_DECAY;
                }
                break;
            case POLY_ENV_DECAY:
                env->current_level -= decay_rate;
                if (env->current_level <= env->sustain_level) {
                    env->current_level = env->sustain_level;
                    env->stage = POLY_ENV_SUSTAIN;
                }
                break;
            case POLY_ENV_SUSTAIN:
                env->current_level = env->sustain_level;
                break;
            case POLY_ENV_RELEASE:
                env->current_level -= release_rate;
                if (env->current_level <= 0.0f) {
                    env->current_level = 0.0f;
                    env->stage = POLY_ENV_IDLE;
                }
                break;
        }
        out[i] = env->current_level;
    }
}
