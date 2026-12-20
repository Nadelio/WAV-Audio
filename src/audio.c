#include "audio.h"

f64 sine(f64 cycle) {
    return sin(2.0 * M_PI * cycle);
}

f64 saw(f64 cycle) {
    return 2.0 * cycle - 1.0;
}

f64 square(f64 cycle) {
    return cycle < 0.5 ? 1.0 : -1.0;
}

f64 white_noise(void) {
    return 2.0 * rand() / RAND_MAX - 1.0;
}

f64 pink_noise(PinkNoiseState* state) {
    f64 white = white_noise();

    state->p0 = 0.99765 * state->p0 + white * 0.0990460;
    state->p1 = 0.96300 * state->p1 + white * 0.2965164;
    state->p2 = 0.57000 * state->p2 + white * 1.0526913;

    return 0.2 * (state->p0 + state->p1 + state->p2 + white * 0.1848);
}

f64 brown_noise(BrownNoiseState* state) {
    state->value = 0.995 * state->value + 0.02 * white_noise();
    return state->value;
}

int beep(u8* data, u32 data_size, u32* offset, u32 sample_rate, SoundWave wave, f64 note_hz, f64 volume, f64 duration) {
    if (data == NULL || offset == NULL || data_size % 2 != 0 ||
        *offset > data_size || *offset % 2 != 0 || sample_rate == 0 ||
        wave < SINE || wave > BROWN_NOUSE ||
        !isfinite(note_hz) || note_hz < 0 ||
        !isfinite(volume) || volume < 0 || volume > 1 ||
        !isfinite(duration) || duration <= 0) {
        return -1;
    }

    f64 sample_count = floor(duration * sample_rate + 0.5);
    if (!isfinite(sample_count) || sample_count < 1 ||
        sample_count > (data_size - *offset) / 2) {
        return -1;
    }

    PinkNoiseState pink = {0};
    BrownNoiseState brown = {0};
    u32 count = (u32)sample_count;
    f64 frequency = fmod(note_hz, sample_rate);

    for (u32 x = 0; x < count; x++) {
        f64 cycle = fmod(frequency * x / sample_rate, 1.0);
        f64 value = 0.0;

        switch (wave) {
            case SINE:        value = sine(cycle); break;
            case SAW:         value = saw(cycle); break;
            case SQUARE:      value = square(cycle); break;
            case WHITE_NOISE: value = white_noise(); break;
            case PINK_NOISE:  value = pink_noise(&pink); break;
            case BROWN_NOUSE: value = brown_noise(&brown); break;
        }

        value = clampf(value, -1.0, 1.0);
        i16 sample = (i16)(volume * INT16_MAX * value);
        u16 bits = (u16)sample;

        data[*offset + 2 * x] = bits & 0xFF;
        data[*offset + 2 * x + 1] = bits >> 8;
    }

    *offset += count * 2;
    return 0;
}

f64 clampf(f64 value, f64 min, f64 max) {
    if(value < min) return min;
    if(value > max) return max;
    return value;
}

/// @brief Writes a 4 byte unsigned integer to a given file
/// @param value value to write to `output_file`
/// @param output_file file to write `value` to
/// @return 1 on failure, 0 on success
int write_u32(u32 value, FILE* output_file) {
    if(output_file == NULL) return 1;

    u8 v[4];
    v[0] = (u8)value;
    v[1] = (u8)(value >> 8);
    v[2] = (u8)(value >> 16);
    v[3] = (u8)(value >> 24);

    return fwrite(v, 1, 4, output_file) != 4;
}

/// @brief Writes a 2 byte unsigned integer to a given file
/// @param value value to write to `output_file`
/// @param output_file file to write `value` to
/// @return 1 on failure, 0 on success
int write_u16(u16 value, FILE* output_file) {
    if(output_file == NULL) return 1;

    u8 v[2];
    v[0] = (u8)value;
    v[1] = (u8)(value >> 8);

    return fwrite(v, 1, 2, output_file) != 2;
}

/// @brief Writes the metadata header to a given file
/// @param data pointer to a WAV metadata header struct
/// @param output_file file to write metadata header to
/// @return Cummulative value of the writing errors from fwrite() calls, returns -1 if either `data` or `output_file` are `NULL`
int write_metadata(Metadata* data, FILE* output_file) {
    if(output_file == NULL) return -1; //? no output file/invalid file stream
    if(data == NULL) return -1; //? invalid Metadata structure

    int result = 0;

    result += (fwrite(data->format_id, 1, 4, output_file) != 4);
    result += write_u32(data->block_size, output_file);
    result += write_u16(data->audio_format, output_file);
    result += write_u16(data->num_channels, output_file);
    result += write_u32(data->frequency, output_file);
    result += write_u32(data->bytes_per_sec, output_file);
    result += write_u16(data->bytes_per_block, output_file);
    result += write_u16(data->bits_per_sample, output_file);
    return result;
}