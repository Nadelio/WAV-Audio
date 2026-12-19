clang ./src/* -Iinclude -Ivendor -o ./build/wav-audio.exe && echo "Successfully compiled"

echo "Running program..."
./build/wav-audio.exe

echo "Running audio file..."
ffplay "output/output.wav"