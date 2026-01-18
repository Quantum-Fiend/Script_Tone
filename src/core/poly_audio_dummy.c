#include "poly_audio.h"
#include <stdlib.h>
#include <stdio.h>

// Dummy implementation
struct poly_audio_stream_t {
    poly_audio_format_t format;
    poly_audio_callback_t callback;
    void* user_data;
    bool is_running;
};

poly_result_t poly_audio_init() {
    printf("[DummyAudio] Init\n");
    return POLY_OK;
}

poly_result_t poly_audio_terminate() {
    printf("[DummyAudio] Terminate\n");
    return POLY_OK;
}

poly_result_t poly_audio_open_stream(
    poly_audio_stream_t** stream,
    poly_audio_format_t* format,
    poly_audio_callback_t callback,
    void* user_data
) {
    if (!stream || !format || !callback) return POLY_ERR_INVALID_ARGS;

    poly_audio_stream_t* s = malloc(sizeof(poly_audio_stream_t));
    if (!s) return POLY_ERR_OUT_OF_MEMORY;

    s->format = *format;
    s->callback = callback;
    s->user_data = user_data;
    s->is_running = false;

    *stream = s;
    printf("[DummyAudio] Stream Opened: %d Hz, %d ch\n", format->sample_rate, format->channels);
    return POLY_OK;
}

poly_result_t poly_audio_start_stream(poly_audio_stream_t* stream) {
    if (!stream) return POLY_ERR_INVALID_ARGS;
    stream->is_running = true;
    printf("[DummyAudio] Stream Started (No actual audio will flow in dummy mode)\n");
    return POLY_OK;
}

poly_result_t poly_audio_stop_stream(poly_audio_stream_t* stream) {
    if (!stream) return POLY_ERR_INVALID_ARGS;
    stream->is_running = false;
    printf("[DummyAudio] Stream Stopped\n");
    return POLY_OK;
}

poly_result_t poly_audio_close_stream(poly_audio_stream_t* stream) {
    if (!stream) return POLY_ERR_INVALID_ARGS;
    free(stream);
    printf("[DummyAudio] Stream Closed\n");
    return POLY_OK;
}
