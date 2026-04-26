-module(dirty_nif).

-export([hello/0, add/2, echo/1, cpu_bound/1, io_bound/1]).

-nifs([hello/0, add/2, echo/1, cpu_bound/1, io_bound/1]).

-on_load(init/0).

-define(APPNAME, dirty_nif).
-define(LIBNAME, dirty_nif).

init() ->
    SoName = case code:priv_dir(?APPNAME) of
        {error, bad_name} ->
            Priv = filename:join([filename:dirname(code:which(?MODULE)), "..", "priv"]),
            filename:join(Priv, ?LIBNAME);
        Dir ->
            filename:join(Dir, ?LIBNAME)
    end,
    erlang:load_nif(SoName, 0).

%% Returns the atom 'hello_world'. Basic NIF example.
hello() -> erlang:nif_error(nif_not_loaded).

%% Adds two integers. Returns badarg on wrong types.
add(_A, _B) -> erlang:nif_error(nif_not_loaded).

%% Returns the binary unchanged (zero-copy for large binaries).
echo(_Bin) -> erlang:nif_error(nif_not_loaded).

%% Burns CPU for N milliseconds. Runs on a dirty CPU scheduler.
cpu_bound(_Ms) -> erlang:nif_error(nif_not_loaded).

%% Blocks for N milliseconds (simulates blocking I/O). Runs on a dirty I/O scheduler.
io_bound(_Ms) -> erlang:nif_error(nif_not_loaded).
