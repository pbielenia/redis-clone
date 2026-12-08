python3 -m venv venv
source venv/bin/activate
python -m pip install -r requirements.txt

conan install . --build=missing -s build_type=Debug
cmake --preset conan-debug
cmake --build --preset conan-debug

python -m pytest tests/integration/test_ping.py -v
