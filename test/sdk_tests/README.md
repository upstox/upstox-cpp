# Live sanity programs

`sanity.cpp` and `sandbox_sanity.cpp` port the C SDK's `test/sdk_tests/sanity.c` and `sandbox_sanity.c`, which port the Python SDK's `sanity.py` and `sandbox_sanity.py`. They call the real Upstox API through the C++ SDK. Each one makes the same calls in the same order as the C program, with the same checks, apart from three changes for the production API: order bodies leave out `is_amo` (the API sets it), a 400 from the place-order calls outside market hours is expected (the API no longer accepts after-market orders), and the orders and GTTs a run places are cancelled when each order block ends:

- A call fails when it throws, when its `status` is not `success`, or when its `data` is not set.
- An expected-error probe fails when the error code is not in the expected list. The code is read from `errors[0].errorCode` or `errors[0].error_code` in the body of the `ApiException` (`e.getContent()`).

On a failure, the program prints the Python message, plus the HTTP status and error body. At the end it prints `N checks, M failed` and exits with status 1 if any check failed. With no token, it prints how to set one and exits with status 1.

`sanity` also runs the Python script's in-memory model checks (news, mutual fund, payment, fundamentals, IPO, payout and US stocks models). Unlike the Python and C scripts, it does not log out at the end, so the token stays valid for the next run.

## Tokens

Both programs read credentials and sample data from `data_token.h`, the counterpart of Python's `data_token.py`:

- `data_token::ACCESS_TOKEN`: the live token. `UPSTOX_ACCESS_TOKEN` overrides it.
- `data_token::SANDBOX_ACCESS_TOKEN`: the sandbox token. `UPSTOX_SANDBOX_ACCESS_TOKEN` overrides it.
- `data_token::ALGO_NAME` and `data_token::SAMPLE_INSTRUMENT_KEY`: sample data for order and quote calls.

The environment variables win when they are set, so you can leave `data_token.h` blank. **Never commit a filled-in `data_token.h`.** If you do edit it, stop git from picking up your local changes:

```bash
git update-index --skip-worktree test/sdk_tests/data_token.h
```

## Building and running

The programs are built with the unit tests when `UPSTOX_BUILD_TESTS` is on. They are not registered with `ctest`.

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix)" -DOPENSSL_ROOT_DIR="$(brew --prefix openssl)" -DUPSTOX_BUILD_TESTS=ON
cmake --build build
UPSTOX_ACCESS_TOKEN=... ./build/test/sdk_tests/sanity                   # live API
UPSTOX_SANDBOX_ACCESS_TOKEN=... ./build/test/sdk_tests/sandbox_sanity   # sandbox
UPSTOX_BASE_URL=<base URL> UPSTOX_ORDER_BASE_URL=<order host> \
  UPSTOX_ACCESS_TOKEN=... ./build/test/sdk_tests/sanity                   # another environment
```

## Account-changing calls

`sanity` places real orders. Read the list before you run it against a real account:

- places v2, v3, multi and GTT orders (LIMIT, quantity 1, priced away from the market) in the main and the algo-name blocks, and cancels multi orders by tag
- at the end of each order block, cancels every order and GTT it placed, so a run leaves nothing open
- exits positions by tag and converts a position

Three constants at the top of `sanity.cpp` gate the other writes. They are all `false` by default, as in Python:

- `RUN_ACCOUNT_SETTING_TESTS`: sets the static IP to `1.2.3.4` and disables the NSE_EQ kill-switch segment. `get_kill_switch` always runs.
- `RUN_DESTRUCTIVE_IPO_TESTS`: applies for an IPO and cancels the order. This blocks funds through UPI.
- `RUN_DESTRUCTIVE_PAYOUT_TESTS`: initiates, modifies and cancels a payout. This moves real money.

`sandbox_sanity` sends orders to the sandbox only.
