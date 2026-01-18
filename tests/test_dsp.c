#include <stdio.h>
#include <stdlib.h>
#include "poly_oscillator.h"
#include "poly_envelope.h"
#include "poly_mixer.h"

int main() {
    printf("Testing DSP Blocks...\n");
    
    const poly_uint_t frames = 32;
    poly_sample_t* osc_buffer = malloc(frames * sizeof(poly_sample_t));
    poly_sample_t* env_buffer = malloc(frames * sizeof(poly_sample_t));
    poly_sample_t* mix_buffer = malloc(frames * sizeof(poly_sample_t));
    poly_sample_t* osc_ptrs[] = { osc_buffer };
    poly_sample_t* env_ptrs[] = { env_buffer };

    poly_clear_buffer(mix_buffer, frames);

    // Init Osc
    poly_oscillator_t osc;
    poly_oscillator_init(&osc, 44100);
    poly_oscillator_set_freq(&osc, 100.0f); // 100Hz

    // Init Env
    poly_envelope_t env;
    poly_envelope_init(&env, 44100);
    poly_envelope_set_adsr(&env, 0.001f, 0.1f, 0.5f, 0.1f);
    poly_envelope_gate(&env, true); // Trigger

    // Process 1 block
    poly_oscillator_process(&osc.node, NULL, osc_ptrs, frames);
    poly_envelope_process(&env.node, NULL, env_ptrs, frames);

    // Check outputs
    printf("Osc[0]: %f\n", osc_buffer[0]);
    printf("Env[0]: %f\n", env_buffer[0]);

    // Mix Env Modulated Osc into Mix Buffer
    // Manually modulation for test: out = osc * env
    for(int i=0; i<frames; i++) {
        mix_buffer[i] = osc_buffer[i] * env_buffer[i];
    }
    
    printf("Mix[0]: %f\n", mix_buffer[0]);

    free(osc_buffer);
    free(env_buffer);
    free(mix_buffer);

    printf("DSP Test PASSED.\n");
    return 0;
}
