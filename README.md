# QueueBudget

QueueBudget is a C++ market microstructure project that asks whether reporting canceled shares by price and side helps a passive execution backtest choose a cheaper execution rule. It compares cancellation counts with taking snapshots more often at roughly the same data budget.

## Project design

Replay Nasdaq order-level events for one stock and use the displayed book as a reference for hypothetical one-share buy orders. Compare three views of the same session:

1. Snapshots every 100 ms plus timestamped executions.
2. The same feed plus canceled-share totals for each price and side.
3. Faster snapshots plus the same executions, with the interval chosen to approximate the second feed's size.

The backtest compares crossing immediately, waiting 500 ms before crossing if unfilled, and waiting 2 seconds before crossing if unfilled. The main outputs are fill accuracy and the excess execution cost of the rule each feed selects.

## Getting started

The project is at Milestone 1. The free LOBSTER AMZN sample for June 21, 2012 is the starting point for learning the message and order-book formats. Download the 10-level sample and extract it into `data/sample/`. Read the two CSVs together: the order-book row shows the displayed state after the corresponding message. [LOBSTER samples](https://php.lobsterdata.com/info/DataSamples.php)

The next milestone checkpoint is to stream a full Nasdaq TotalView-ITCH session and retain the events for one symbol. [Nasdaq ITCH sample files](https://emi.nasdaq.com/ITCH/Nasdaq%20ITCH/)

Development uses Windows with Python and the MSYS2 C++ compiler. Raw data lives in `data/`, and the assignment guide and generated reports live in `output/`. Both folders are local and ignored by Git.
