#define _POSIX_C_SOURCE 200809L

#include <erl_nif.h>
#include <time.h>

static ERL_NIF_TERM
nif_hello(ErlNifEnv *env, int argc, const ERL_NIF_TERM argv[])
{
    (void)argc; (void)argv;
    return enif_make_atom(env, "hello_world");
}

static ERL_NIF_TERM
nif_add(ErlNifEnv *env, int argc, const ERL_NIF_TERM argv[])
{
    long a, b;
    (void)argc;
    if (!enif_get_long(env, argv[0], &a) ||
        !enif_get_long(env, argv[1], &b))
        return enif_make_badarg(env);
    return enif_make_long(env, a + b);
}

static ERL_NIF_TERM
nif_echo(ErlNifEnv *env, int argc, const ERL_NIF_TERM argv[])
{
    ErlNifBinary bin;
    (void)argc;
    if (!enif_inspect_binary(env, argv[0], &bin))
        return enif_make_badarg(env);
    return argv[0];
}

/*
 * cpu_bound/1 — busy-loops for N milliseconds.
 *
 * Runs on a dirty CPU scheduler (ERL_NIF_DIRTY_JOB_CPU_BOUND) so it does
 * not block regular Erlang schedulers during long computations.
 */
static ERL_NIF_TERM
nif_cpu_bound(ErlNifEnv *env, int argc, const ERL_NIF_TERM argv[])
{
    long ms;
    (void)argc;
    if (!enif_get_long(env, argv[0], &ms) || ms < 0)
        return enif_make_badarg(env);

    struct timespec deadline;
    clock_gettime(CLOCK_MONOTONIC, &deadline);
    deadline.tv_nsec += ms * 1000000L;
    deadline.tv_sec  += deadline.tv_nsec / 1000000000L;
    deadline.tv_nsec %= 1000000000L;

    volatile long x = 0;
    struct timespec now;
    do {
        for (int i = 0; i < 100000; i++) x += i;
        clock_gettime(CLOCK_MONOTONIC, &now);
    } while (now.tv_sec < deadline.tv_sec ||
             (now.tv_sec == deadline.tv_sec && now.tv_nsec < deadline.tv_nsec));

    (void)x;
    return enif_make_atom(env, "ok");
}

/*
 * io_bound/1 — blocks the calling thread for N milliseconds via nanosleep.
 *
 * Runs on a dirty I/O scheduler (ERL_NIF_DIRTY_JOB_IO_BOUND) because it
 * blocks the OS thread, which would stall a regular Erlang scheduler.
 */
static ERL_NIF_TERM
nif_io_bound(ErlNifEnv *env, int argc, const ERL_NIF_TERM argv[])
{
    long ms;
    (void)argc;
    if (!enif_get_long(env, argv[0], &ms) || ms < 0)
        return enif_make_badarg(env);

    struct timespec ts = {
        .tv_sec  = ms / 1000,
        .tv_nsec = (ms % 1000) * 1000000L
    };
    nanosleep(&ts, NULL);

    return enif_make_atom(env, "ok");
}

static ErlNifFunc nif_funcs[] = {
    {"hello",     0, nif_hello,     0},
    {"add",       2, nif_add,       0},
    {"echo",      1, nif_echo,      0},
    {"cpu_bound", 1, nif_cpu_bound, ERL_NIF_DIRTY_JOB_CPU_BOUND},
    {"io_bound",  1, nif_io_bound,  ERL_NIF_DIRTY_JOB_IO_BOUND},
};

ERL_NIF_INIT(dirty_nif, nif_funcs, NULL, NULL, NULL, NULL)
