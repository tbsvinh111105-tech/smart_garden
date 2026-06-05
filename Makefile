# Convenience commands. Requires PlatformIO CLI.

.PHONY: build upload monitor clean check

build:
	pio run

upload:
	pio run --target upload

monitor:
	pio device monitor --baud 115200

clean:
	pio run --target clean

check:
	bash scripts/check_repo.sh
