#define _CRT_SECURE_NO_WARNINGS

#include "audio.h"

int main(void) {
	i32 frequency = 44100;
	i32 seconds = 4;
	u32 data_size = frequency * seconds * 2; //? multiply by 2 for the 2 bytes per sample
	u8* data = (u8*)calloc(data_size, 1);
	if(data == NULL) {
		fprintf(stderr, "Failed to allocate audio data.\n");
		return 1;
	}

	FILE* output = fopen("output/output.wav", "wb");
	if(output == NULL) {
		perror("Failed to open file: 'output/output.wav'");
		free(data);
		return 1;
	}

	fprintf(output, "RIFF"); //? magic file identifier

	u32 riff_size = data_size + (data_size & 1) + 24 + 4 + 8; //? +24 for metadata header, +4 for the "WAVE" bytes, +8 for data chunk header
	u8 filesize[4] = {
		riff_size & 0xFF,
		(riff_size >> 8) & 0xFF,
		(riff_size >> 16) & 0xFF,
		(riff_size >> 24) & 0xFF
	};
	fwrite(filesize, 1, 4, output); //? file size (file size - 8 bytes for "RIFF" and file size bytes)
	
	fprintf(output, "WAVE"); //? format specifier
	
	Metadata meta = (Metadata){ //? build metadata
		.format_id = { 0x66, 0x6D, 0x74, 0x20 }, //? "fmt "
		.block_size = 16, //? bytes
		.audio_format = 1, //? PCM integer
		.num_channels = 1,
		.frequency = frequency, //? sample rate in Hertz
		.bytes_per_sec = frequency * (1 * 16 / 8), //? frequency * bytes_per_block
		.bytes_per_block = 1 * 16 / 8, //? (num_channels * bits_per_sample) / 8
		.bits_per_sample = 16
	};

	int result = write_metadata(&meta, output); //? write metadata to file
	if(result == -1) {
		fprintf(stderr, "Output file stream or metadata header struct is NULL.\n");
		free(data);
		fclose(output);
		return 1;
	} else if(result != 0) {
		fprintf(stderr, "Failed to write metadata to file %d times.\n", result);
		free(data);
		fclose(output);
		return 1;
	}

	fwrite((char[]){ 'd', 'a', 't', 'a' }, 1, 4, output); //? write data chunk header

	//? write size of data chunk
	u8 chunk_size[4] = {
		data_size & 0xFF,
		(data_size >> 8) & 0xFF,
		(data_size >> 16) & 0xFF,
		(data_size >> 24) & 0xFF
	};
	fwrite(chunk_size, 1, 4, output);

	u32 offset = 0;
	f64 volume = 0.10;
	if (
		//? add notes
		beep(data, data_size, &offset, meta.frequency, SAW, G5, volume, 0.25) != 0 || //? note 1
	    beep(data, data_size, &offset, meta.frequency, SAW, C5, volume, 0.25) != 0 || //? note 2
		beep(data, data_size, &offset, meta.frequency, SAW, D5, volume, 0.25) != 0 || //? note 3
		beep(data, data_size, &offset, meta.frequency, SAW, C5, volume, 0.25) != 0 || //? ...
		beep(data, data_size, &offset, meta.frequency, SAW, G5, volume, 0.25) != 0 ||
		beep(data, data_size, &offset, meta.frequency, SAW, D5, volume, 0.25) != 0 ||
		beep(data, data_size, &offset, meta.frequency, SAW, G5, volume, 0.25) != 0
	) {
		fprintf(stderr, "Failed to generate audio.\n");
		free(data);
		fclose(output);
		return 1;
	}

	if(fwrite(data, 1, data_size, output) != data_size) { //? write sample data
		perror("Failed during writing samples");
		free(data);
		fclose(output);
		return 1;
	}

	free(data);
	fclose(output);
	return 0;
}
