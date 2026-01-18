#ifndef POLY_AUDIO_H
#define POLY_AUDIO_H

#include "poly_types.h"

// Opaque stream handler
typedef struct poly_audio_stream_t poly_audio_stream_t;

/**
 * @brief Audio processing callback signature.
 * @param input Buffer containing input samples (interleaved if > 1 channel).
 * @param output Buffer to write output samples to.
 * @param frame_count Number of frames per buffer.
 * @param user_data Pointer passed to open_stream.
 * @return 0 to continue, non-zero to stop.
 */
typedef int (*poly_audio_callback_t)(
    const void* input, void* output,
    unsigned long frame_count,
    void* user_data
);

/**
 * @brief Initialize the audio subsystem.
 */
poly_result_t poly_audio_init();

/**
 * @brief Terminate the audio subsystem.
 */
poly_result_t poly_audio_terminate();

/**
 * @brief Open an audio stream.
 */
poly_result_t poly_audio_open_stream(
    poly_audio_stream_t** stream,
    poly_audio_format_t* format,
    poly_audio_callback_t callback,
    void* user_data
);

/**
 * @brief Start processing audio.
 */
poly_result_t poly_audio_start_stream(poly_audio_stream_t* stream);

/**
 * @brief Stop processing audio.
 */
poly_result_t poly_audio_stop_stream(poly_audio_stream_t* stream);

/**
 * @brief Close the stream and free resources.
 */
poly_result_t poly_audio_close_stream(poly_audio_stream_t* stream);

#endif // POLY_AUDIO_H
