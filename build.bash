clang ./src/* -Iinclude -Ivendor -o ./build/wav-audio.exe && echo "Successfully compiled"

mkdir -p "./output"

echo "Running program..."
./build/wav-audio.exe && echo "Running audio file..." && ffplay "output/output.wav"