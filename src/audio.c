#include "audio.h"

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