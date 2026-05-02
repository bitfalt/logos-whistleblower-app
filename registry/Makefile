SHELL := /bin/bash
IDL_FILE := whistleblower_registry-idl.json
PROGRAM_BIN := methods/guest/target/riscv32im-risc0-zkvm-elf/docker/whistleblower_registry.bin
.PHONY: build idl cli deploy inspect clean
build:
	cargo risczero build --manifest-path methods/guest/Cargo.toml
idl:
	spel generate-idl whistleblower_registry/src/lib.rs > $(IDL_FILE)
cli:
	cargo run --bin whistleblower_registry_cli -- $(ARGS)
deploy:
	test -f "$(PROGRAM_BIN)" || (echo "missing $(PROGRAM_BIN); run make build"; exit 1)
	wallet deploy-program $(PROGRAM_BIN)
inspect:
	cargo run --bin whistleblower_registry_cli -- inspect $(PROGRAM_BIN)
clean:
	rm -f $(IDL_FILE)
