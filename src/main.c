#define _CRT_SECURE_NO_WARNINGS
#include "audio.h"

int main(void) {
	char data[512] = { 0 }; //? 256 16-bit samples

	FILE* output = fopen("output/output.wav", "wb");
	if(output == NULL) {
		perror("Failed to open file: 'output/output.wav'");
		return 1;
	}

	fprintf(output, "RIFF"); //? magic file identifier

	u32 riff_size = sizeof(data) + (sizeof(data) & 1) + 24 + 4 + 8; //? +24 for metadata header, +4 for the "WAVE" bytes, +8 for data chunk header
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
		.frequency = 44100, //? standarad frequency
		.bytes_per_sec = 44100 * (1 * 16 / 8), //? freq * bytes_per_block
		.bytes_per_block = 1 * 16 / 8, //? (num_channels * bits_per_sample) / 8
		.bits_per_sample = 16
	};

	int result = write_metadata(&meta, output); //? write metadata to file
	if(result == -1) {
		fprintf(stderr, "Output file stream or metadata header struct is NULL.\n");
		fclose(output);
		return 1;
	} else if(result != 0) {
		fprintf(stderr, "Failed to write metadata to file %d times.\n", result);
		fclose(output);
		return 1;
	}

	fwrite((char[]){ 'd', 'a', 't', 'a' }, 1, 4, output); //? write data chunk header

	//? write size of data chunk
	u8 chunk_size[4] = {
		sizeof(data) & 0xFF,
		(sizeof(data) >> 8) & 0xFF,
		(sizeof(data) >> 16) & 0xFF,
		(sizeof(data) >> 24) & 0xFF
	};
	fwrite(chunk_size, 1, 4, output);

	//?                sizeof(data) / sample size in bytes (2 bytes)
	for(u32 i = 0; i < (sizeof(data) / 2); i++) { //? generate sampled data
		// --- Generate Sample Step ---
		i16 sample = 0; //? samples are signed, so need to treat samples as signed ints

		// --- Serialize Step ---
		u16 bits = (u16)sample; //? get raw sample data for writing
		data[2 * i] = bits & 0xFF; //? low byte
		data[(2 * i) + 1] = bits >> 8; //? high byte
	}

	if(fwrite(data, 1, sizeof(data) / sizeof(data[0]), output) != sizeof(data)) { //? write sample data
		perror("Failed during writing samples");
		fclose(output);
		return 1;
	}

	fclose(output);
	return 0;
}
