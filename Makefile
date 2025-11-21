#!make
SHELL:=/bin/bash

# ###############################################
# A set of execution recipes (all PHONY).
# In essence, a programmatic entrypoint into the app.
# Run `make` for help.
# ###############################################

# pp - pretty print function
yellow := $(shell tput setaf 3)
normal := $(shell tput sgr0)
define pp
	@printf '$(yellow)$(1)$(normal)\n'
endef

.PHONY: help
help: Makefile
	@echo " Choose a command to run:"
	@sed -n 's/^##//p' $< | column -t -s ':' | sed -e 's/^/ /'

## init: 🏌️ initialize the project
.PHONY: init
init:
	$(call pp,initializing project)
	git config core.hooksPath hooks
	rm -rf build && mkdir build
	python3 -m venv .venv
	source .venv/bin/activate && \
		pip install gcovr conan && \
		conan install . --lockfile=conan.lock --build=missing -s build_type=Debug && \
		conan install . --lockfile=conan.lock --build=missing -s build_type=Release
	cmake --preset=release
	cmake --preset=debug

## lock: 📦 update Conan dependency lock file (NB run after adding dependencies to conanfile.txt, but before installing)
.PHONY: lock
lock:
	$(call pp,updating conan lock file to match contents of conanfile.txt)
	source .venv/bin/activate && \
		conan lock create . --profile:host=default -s build_type=Debug   --lockfile-out=conan.lock && \
		conan lock create . --profile:host=default -s build_type=Release --lockfile=conan.lock --lockfile-out=conan.lock

## build-debug: 🔨 compile (debug)
.PHONY: build-debug
build-debug:
	$(call pp,NB assuming `make init` has been called)
	cmake --preset=debug
	cmake --build --preset=debug

## build-release: 🏎️ compile (prod)
.PHONY: build-release
build-release:
	cmake --preset=release
	cmake --build --preset=release

## build-superfast: 🏎️ compile (superfast)
.PHONY: build-release
build-superfast:
	cmake --preset=superfast
	cmake --build --preset=superfast

## bench: ⏱️ build and run benchmarks
.PHONY: bench
bench:
	cmake --build --preset release
	build/Release/benchmarks \
	--benchmark_out=bench_results.json \
  	--benchmark_out_format=json \
	--benchmark_report_aggregates_only=false

## tidy: 🧹 tidy things up before committing code
.PHONY: tidy
tidy:
	find benchmarks/ \( -name '*.cpp' -o -name '*.hpp' -o -name '*.c' -o -name '*.h' \) -exec clang-format -i {} +	
	hooks/check_shell.sh
	hooks/check_clang_tidy.sh
