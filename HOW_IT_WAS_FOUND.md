# How the tour was found

## In a few sentences

The tour is built from 36 rectangles. Each rectangle puts four numbers on its corners, chosen so that the numbers in one row or one column always pair up to the same few sums. The program also keeps the right mix of these pairs in every row and column. Together this makes every row and column add up to 870 by simple counting, so only the two diagonals are left to chance.

The easy tours of this kind have every rectangle centred on the board, but their diagonals can never both work. So the program starts from a centred tour, moves a few rectangles off centre, and keeps going as long as the result is still a closed knight's tour. For each new tour it also tries starting the count at 37, 73 or 109 instead of 1, and checks all 26 sums each time. After thousands of such tours, one had both diagonals equal to 870. In that tour only four of the 36 rectangles are off centre.

## The rectangles

![Rectangles](rectangles.png)

Step 1 puts the numbers 1, 54, 73 and 126 on the corners of a rectangle. Step 2 puts 2, 53, 74 and 125 on another one, and so on. When all 36 are placed, the numbers 1 to 144 should form four paths that join into one closed tour. The rectangles alone do not guarantee this, so the program also requires every number to be a knight's move away from the next one, and 144 from 1.

| Step s | Numbers on the corners | Sums along the rows | Sums along the columns |
|---|---|---|---|
| 1 to 18 | s, 55-s, 72+s, 127-s | 55 and 199 | 127 and 127 |
| 19 to 36 | s, 91-s, 72+s, 163-s | 91 and 235 | 163 and 163 |

The rows and columns need two more conditions, which the program also requires:

- **Columns.** Each column has exactly three pairs of 127 and three pairs of 163: 3 × 127 + 3 × 163 = 870.
- **Rows.** Each row has as many pairs of 55 as of 235, and as many pairs of 199 as of 91. Since 55 + 235 = 290 and 199 + 91 = 290, the six pairs in a row make three such combinations: 3 × 290 = 870.

## Questions people may ask

**Why can't a fully centred tour work?**
In a centred tour, the numbers x and x + 72 always stand in opposite cells. A diagonal then holds six such pairs, so its sum is 2 × (six numbers added up) + 432. All cells of a diagonal have the same colour, and a knight changes colour with every move, so those six numbers are all odd or all even. Their sum is even, which makes the diagonal sum divisible by 4. But 870 is not divisible by 4. George Jelliss gave a similar argument for a related symmetric type and concluded that a solution must break the symmetry.

**How do we know the tour is correct?**
Run `check.py`. It checks that every number from 1 to 144 appears once, that each step is a knight's move (also from 144 back to 1), and that all 26 sums are 870. You can also check it by hand.

**Did a computer try all tours?**
No. There are far too many. The program searches at random inside this one family.

**Is it the only one?**
Unknown. Every run so far ended at this same tour, apart from turning, mirroring, walking it backwards, and starting the count at another cell. Tours outside this family were not searched in the same way.

**What was tried first and did not work?**
Random changes to closed magic tours published by Awani Kumar. That search reached more than 16,000 different pairs of diagonal sums. The closest tour was off by 4 in total over both diagonals.

**What did the AI do?**
Claude, an AI model made by Anthropic, proposed the method, wrote the programs, ran the search and drafted these texts.

I suggested looking at magic knight's tours and decided to run this search. I ran `check.py` on my own computer, and it confirmed the tour. With Claude's help, I also looked for earlier examples on Google Scholar, arXiv, Zenodo, in Jelliss's book and in the tour lists on magictour.free.fr, and found none.

I decided to publish this, and I am responsible for any mistakes.

**Is it really the first?**
Searches on 27 December 2026, including Google Scholar, arXiv, Zenodo, GitHub and the tour lists on magictour.free.fr, found no earlier example.