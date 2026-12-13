python3 -m venv venv
source venv/bin/activate
python -m pip install -r requirements.txt

conan install . --build=missing -s build_type=Debug
cmake --preset conan-debug
cmake --build --preset conan-debug --parallel

conan install . -o "&:build_tests=True" --build=missing -s build_type=Debug
python -m pytest tests/integration/test_ping.py -v
