# Personal Finance Tracker (ICCS121 A02)

A command line finance tracker written in C. It keeps income and expense
transactions in a linked list while running and reads/writes a log file only
on startup (resume) and on quit.

## Build

```
make
```

This cleans, compiles, and creates `dist/fintrack.zip`. To just build the
executable:

```
make build
```

The executable lands in `release/fintrack`.

## Run

```
./release/fintrack
```

## Commands

- `add income` - add an income entry (description, amount, position)
- `add expense` - add an expense entry
- `delete <position>` - mark a transaction for deletion
- `print` - show all transactions and the balance
- `quit` - save to the log file and exit

## Structure

```
src/       source files (.c)
include/   header files (.h)
logs/      transaction_log.txt
release/   compiled executable
dist/      packaged zip
report/    summary.pdf
Makefile   build automation
```

The write to the log file is delayed until quit, so stopping early leaves the
saved file unchanged. See `report/summary.pdf` for the full write up.
