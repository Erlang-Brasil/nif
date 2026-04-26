-module(dirty_nif_tests).

-include_lib("eunit/include/eunit.hrl").

hello_test() ->
    ?assertEqual(hello_world, dirty_nif:hello()).

add_test() ->
    ?assertEqual(3,  dirty_nif:add(1, 2)),
    ?assertEqual(0,  dirty_nif:add(0, 0)),
    ?assertEqual(-1, dirty_nif:add(1, -2)),
    ?assertException(error, badarg, dirty_nif:add(a, 1)),
    ?assertException(error, badarg, dirty_nif:add(1, b)).

echo_test() ->
    ?assertEqual(<<"hello">>, dirty_nif:echo(<<"hello">>)),
    ?assertEqual(<<>>,        dirty_nif:echo(<<>>)),
    ?assertException(error, badarg, dirty_nif:echo(not_a_binary)).

cpu_bound_test() ->
    ?assertEqual(ok, dirty_nif:cpu_bound(10)),
    ?assertException(error, badarg, dirty_nif:cpu_bound(-1)),
    ?assertException(error, badarg, dirty_nif:cpu_bound(atom)).

io_bound_test() ->
    ?assertEqual(ok, dirty_nif:io_bound(10)),
    ?assertException(error, badarg, dirty_nif:io_bound(-1)),
    ?assertException(error, badarg, dirty_nif:io_bound(atom)).
