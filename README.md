# A closed 12×12 knight's tour with magic rows, columns and both diagonals

[![DOI](https://zenodo.org/badge/github/1514037816.svg)](https://doi.org/10.5281/zenodo.25693455)

A knight visits every cell of a 12×12 board once and ends one move away from where it started. The cells are numbered 1 to 144 in the order of the visit. In this tour every row, every column and both main diagonals add up to 870.

Many texts call a tour "magic" when only its rows and columns have the same sum. Here "fully magic" means that both main diagonals have it too.

This appears to be the first closed tour of this kind on the 12×12 board, which is also the smallest square board where one can exist. I found no earlier example. It was found on 27 December 2026 with the help of Claude (AI).

![The tour](tour.png)

```
 23  62 119 116  75  64  27 124  83  80  29  68
118 115  22  63  26 123  76  65  28  69  84  81
 61  24 117 120  59  74 125  32  79  82  67  30
114  21  60  25 126  77 122  73  66  31  70  85
 15 110  19  58 121 108 127  78  33  72  89  40
 20 113  16 109 128  57  34 107  90  39  86  71
143  14 111  18  35 106 129  56  37  88  41  92
112  17 144 105  52  55  36   3 130  91  38  87
 13 142 103 138   1   4  51  54  97 132  93  42
102 139  10   7 104  53   2 131  48  45  96 133
  9  12 141 100 137  50   5  98 135  94  43  46
140 101   8  11   6  99 136  49  44  47 134  95
```

It is still fully magic if you start counting at 73 instead of 1.

## The question it answers

- George Jelliss, [Knight's Tour Notes 9: Magic](https://www.mayhematics.com/ktn/KTN9_Magic.pdf) (2019), page 68: "A question still unanswered is: can diagonal magic be achieved in a 12×12 closed tour?" The same question is on the older web page [12 by 12 Magic Knight's Tours](https://www.mayhematics.com/t/md.htm).
- Awani Kumar, [Games and Puzzles Journal 42](https://www.mayhematics.com/j/gpj42.htm) (2005), an article about the 12×12 board, asks whether there is a closed tour with magic rows, columns and both diagonals. In [issue 32](https://www.mayhematics.com/j/gpj32.htm) (2004) Kumar had already written that such a tour "has remained elusive".
- Carlos Rivera, [Prime Puzzles 1141](https://www.primepuzzles.net/puzzles/puzz_1141.htm), asks for a closed 12×12 tour with magic rows, columns and both diagonals.

Jelliss lists four earlier fully magic 12×12 tours, all found by [Awani Kumar in 2003](https://www.mayhematics.com/j/gpj26.htm). None of them is closed. On larger boards closed ones were already known, such as the 32×32 tour by H. E. de Vasa from 1956 (page 78 of the same book).

**Update, January 2027:** such tours exist for every board whose side is a multiple of 4, from 12 up, and for no other. The proof is in [magic-knight-tours-all-sizes](https://github.com/kindanoob/magic-knight-tours-all-sizes).

## Why no smaller board works

- **Odd sides:** a knight changes colour with every move, so a closed tour needs an even number of cells.
- **2×2 and 4×4:** no knight's tour exists at all.
- **6×6 and 10×10:** when the side is 2 more than a multiple of 4, no knight's tour has magic rows and columns ([Jelliss, 2003, Theorem 4](https://mayhematics.com/t/mg.htm)).
- **8×8:** a full computer search in 2003 by Jean-Charles Meyrignac, Hugues Mackay and Guenter Stertenbrink found 140 tours with magic rows and columns. A tour and its turned, mirrored and reversed versions are counted as one. [None has two magic diagonals](https://mathworld.wolfram.com/news/2003-08-06/magictours). The [full list](http://magictour.free.fr/mkts) is public, and [Yann Denef](http://ydenef.free.fr/english/index_fren.htm) found the same 140 tours with a separate program.

## Check it yourself

You need Python 3 and nothing else. In this folder:

```
python check.py
```

It prints all 26 sums and then `CORRECT`. To check another file, add its name, for example `python check.py found.txt`. On Linux or macOS the command may be `python3` instead of `python`.

## Find it again

You need a C++ compiler. On Windows (PowerShell):

```
g++ -O3 -std=c++17 -o search.exe search.cpp
.\search.exe
```

On Linux or macOS:

```
g++ -O3 -std=c++17 -o search search.cpp
./search
```

The search is random. With random seeds 1 to 4 it usually took between 10 seconds and 5 minutes on one core. A slower or busy computer needs longer (up to 14 minutes in one test), and another compiler can need a different time for the same seed. To try another random seed, add a number, for example `.\search.exe 2`. The result is saved in `found.txt`. It can be the same tour turned, mirrored, walked backwards or numbered from another starting cell.

## Files

| File | What it is |
|---|---|
| `tour.txt` | The tour as 12 lines of 12 numbers |
| `tour.png` | A picture of it |
| `check.py` | Checks the tour |
| `HOW_IT_WAS_FOUND.md` | How it was found, with answers to likely questions |
| `rectangles.png` | The picture used in that explanation |
| `search.cpp` | The search program |
| `LICENSE` | MIT licence: anyone may reuse the files if they keep the notice |

## Credits

- **George Jelliss** and **Awani Kumar** both asked the question. Jelliss also showed that a related symmetric type of tour can never have magic diagonals.
- **Awani Kumar** found the four earlier fully magic 12×12 tours that Jelliss lists. Kumar's closed magic tours were the starting point of our first attempts.
- **Guenter Stertenbrink** described a [method for symmetric closed magic tours](https://knighttours.createaforum.com/magic-tours/a-method-to-create-symmetric-closed-magic-knight-tours-on-4m4n-rectangles/) in March 2024. It builds a tour from two parts and their mirrored, turned and reversed copies, eight parts in all. The centred starting tours used here are of the same type. Stertenbrink's [file of such 12×12 tours](http://magictour.free.fr/cxc.mtn), also from March 2024, holds 27,319 different ones, and all 300 starting tours that we compared are in it. The difference here is the next step: the search moves some rectangles off centre and still keeps every row and column at 870, which makes magic diagonals possible.

If you know an earlier example, please open an issue and I will correct this page.

## How AI was used

This project was developed under my direction with extensive assistance from Claude (Anthropic): the search method, the Python and C++ code, running the search, and drafting the texts. OpenAI Codex checked the tour with its own program and found mistakes in the code and texts, which are now fixed. After publication, a separate Claude session checked the tour, the programs, the sources and the texts again, and its corrections are in version 1.0.1.

I suggested magic knight's tours as the topic, decided to run this search, ran `check.py` on my own computer, and searched for earlier examples, with Claude's help. I read the problem statement and the texts, and I looked through the code. I did not check every line of the code myself. I take full responsibility for this repository.

The tour is mechanically checked by `check.py`. There is no Lean proof here.

Author: Evgenii Pavlov
