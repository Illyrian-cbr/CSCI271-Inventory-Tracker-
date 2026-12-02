# CSCI 271 — Milestone 4 Test Plan

**Project:** Inventory Tracker  
**Team:** Google Founders — Eris Vokshi, Ammar Ahmad, Robert Lopez, Steven Jimenez  
**Test date:** December 2, 2026  
**Version tested:** Final integrated `Inventory_Tracker.cpp`

## Testing setup

The final source was compiled with C++11 and warnings enabled:

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic -Werror Inventory_Tracker.cpp -o Inventory_Tracker
```

The tests below were run with automated console input and temporary inventory files, independently of the repository's sample data file. Each case starts with a fresh working directory. For rows marked **Base**, the initial `inventory.txt` contains:

```text
Coffee Beans
8 6.75
Water Bottle
2 3.5
Notebook
12 1.25
```

For rows marked **Empty**, no inventory file exists at startup. An arrow separates successive console entries; **[blank]** means an empty input line, **[spaces]** means a line containing only spaces, and **EOF** means the input ends. Option 7 saves and exits.

## Test cases

| # | Feature | Initial data and input | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| 1 | Missing file and empty display | Empty: 2 → 7 | Program starts without a saved file, displays an empty-inventory message, and saves an empty file. | Missing-file message, empty-inventory message and successful save; file contains no records. | Pass |
| 2 | Add item; zero values | Empty: 1 → Free Sample → 0 → 0 → 2 → 7 | Accept the name with a space, quantity 0 and price 0. | Item added and displayed; saved record is Free Sample, 0, 0. | Pass |
| 3 | Add input validation | Empty: 1 → [blank] → [spaces] → USB Cable → abc → -4 → 2.5 → 12abc → 1000001 → 4 → wrong → -1 → 1.2junk → 1000001 → 2.99 → 7 | Reject invalid names, quantities and prices; store only valid entries. | Invalid-name, invalid-number and invalid-price messages appear; only USB Cable, 4, 2.99 is saved. | Pass |
| 4 | Menu validation | Empty: 0 → 8 → abc → 2.5 → 7abc → 7 | Reject invalid menu input and accept 7 only. | Validation message displayed; program exits and saves an empty file. | Pass |
| 5 | Linear search | Base: 3 → [blank] → [spaces] → Water Bottle → 3 → Mouse → 7 | Reject blank names; find Water Bottle at index 1 (position 2); report Mouse missing. | All expected messages appear; saved records remain unchanged. | Pass |
| 6 | Update quantity | Base: 4 → 1 → Water Bottle → 1 → -1 → 1.5 → 9 → 7 | Reject invalid quantities; update only Water Bottle's quantity to 9. | Water Bottle changes to quantity 9 and retains price 3.50; other records remain unchanged. | Pass |
| 7 | Update price | Base: 4 → 1 → Notebook → 2 → 0 → 7 | Update Notebook's price to 0 without changing its quantity or other records. | Notebook has quantity 12 and price 0; other records remain unchanged. | Pass |
| 8 | Missing update/delete | Base: 4 → 1 → Unknown → 4 → 2 → Unknown → 7 | Both operations report that the item was not found; preserve all records. | Both not-found messages appear; saved records remain unchanged. | Pass |
| 9 | Delete item | Base: 4 → 2 → Water Bottle → 2 → 7 | Delete the middle item and keep the remaining fields aligned. | Coffee Beans (8, 6.75) and Notebook (12, 1.25) remain; Water Bottle is absent. | Pass |
| 10 | Ascending sort | Base: 5 → 0 → 1 → 2 → 7 | Reject invalid sort order; reorder by quantity 2, 8, 12 and keep prices with the correct names. | Water Bottle (2, 3.50), Coffee Beans (8, 6.75), Notebook (12, 1.25). | Pass |
| 11 | Descending sort | Base: 5 → 2 → 2 → 7 | Reorder by quantity 12, 8, 2 and keep complete records together. | Notebook (12, 1.25), Coffee Beans (8, 6.75), Water Bottle (2, 3.50). | Pass |
| 12 | Statistics | Base: 6 → -2 → abc → 8 → 7 | Reject invalid thresholds; total 22, average about 7.33, highest 12, lowest 2, one item below 8. | Expected total, average, highest, lowest and below-threshold count are displayed. Data remains unchanged. | Pass |
| 13 | Empty-inventory operations | Empty: 2 → 3 → X → 4 → 1 → 4 → 2 → 5 → 6 → 7 | Display, search, update, delete, sort and statistics handle empty inventory without crashing. | Appropriate empty/not-found messages are displayed; the saved file is empty. | Pass |
| 14 | One-item inventory | Only Coffee Beans (8, 6.75): 5 → 2 → 6 → 8 → 7 | Sorting preserves the one record; total 8, zero items below threshold 8. | Record remains unchanged; sort and expected statistics messages appear. | Pass |
| 15 | Invalid saved records | File containing Good (4, 2.5), Bad (numeric line 2.5), Bad2 (numeric line 1+2), Bad3 (-1, 3), a spaces-only name (2, 1), Also Good (0, 0), and an incomplete name-only record; 2 → 7 | Report malformed and incomplete records and retain the two valid records. | Invalid-record and incomplete-record warnings appear; Good and Also Good are retained. | Pass |
| 16 | Windows-format data | File with Windows CRLF line endings containing Water Bottle (2, 3.50): 3 → Water Bottle → 7 | Load the name correctly without a trailing carriage return. | Search finds Water Bottle at index 0 and the record is saved correctly. | Pass |
| 17 | Interrupted add | Empty: 1 → Incomplete → 5 → EOF | Do not store a partial record when the price is missing. | Program exits and saves an empty file. | Pass |
| 18 | Save failure | A directory named inventory.txt prevents file creation: 7 → EOF | Report the save error, return to the menu for a retry, and terminate with an error if input ends. | Save error and retry message appear; process returns exit code 1. | Pass |
| 19 | Save and reload | Empty, first run: 1 → Desk Lamp → 5 → 19.99 → 1 → Pen → 2 → 0.3333333333333333 → 7. Second run in the same directory: 2 → 3 → Pen → 7. | Saved records are loaded on restart; Pen is found at index 1; saved values remain unchanged. | Load success, Desk Lamp display and Pen search match are verified; saved file contents are identical after the second run. | Pass |
| 20 | Blank numeric input | Empty: [blank] → [spaces] → 1 → USB Cable → [blank] → [spaces] → 2 → [blank] → [spaces] → 2.99 → 2 → 7 | Re-prompt for blank menu, quantity and price entries; do not accidentally skip into the next prompt. | Validation messages appear; USB Cable is added and saved with quantity 2 and price 2.99. | Pass |

## Bugs found and corrected during integration

- **Updating an item:** The temporary index of 0 was replaced with the result of the linear search, so the selected item is updated instead of the first record.
- **Input handling:** Input validation now clears invalid input and consumes remaining characters on the line. This prevents leftover input from interfering with the next menu or item-name prompt.
- **Sorting:** Both direction choices are supported, and the pointer swap keeps each record's name, quantity and price together.
- **Statistics:** The threshold range was corrected so a positive threshold can be entered.
- **File I/O:** Invalid saved records are reported, and the save/load format is consistent.

## Results

- Compilation: successful, with zero warnings.
- Test cases passed: **20 out of 20**.
- Test cases failed: **0**.

The results above are from actual runs of the final integrated source code.
