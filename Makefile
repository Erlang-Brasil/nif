.PHONY: all build test eunit shell dialyzer clean

REBAR3 := rebar3

all: build

build:
	$(REBAR3) compile

test:
	$(REBAR3) ct

eunit:
	$(REBAR3) as test compile
	$(REBAR3) eunit

shell:
	$(REBAR3) shell

dialyzer:
	$(REBAR3) dialyzer

clean:
	$(REBAR3) clean
	rm -rf _build/
	rm -f priv/*.so
