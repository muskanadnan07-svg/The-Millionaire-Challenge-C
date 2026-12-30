# The Millionaire Challenge (PRO)

A console-based quiz game built in **C** inspired by the classic "Who Wants to Be a Millionaire?" format. Players answer 10 progressively challenging C programming MCQs to win up to **Rs. 1,000,000**, with 3 strategic lifelines and automatic score saving.

---

## Features

- **10 Graded C Programming Questions**: Divided into Basic (Q1–Q3), Intermediate (Q4–Q6), and Advanced/Final (Q7–Q10) tiers.
- **Prize Ladder**: Rewards scale from Rs. 1,000 up to Rs. 1,000,000.
- **3 Unique Lifelines** *(each can be used once per game)*:
  - **75/25**: Removes 1 wrong option, leaving 3 choices.
  - **Audience Poll**: Displays simulated audience voting percentages (with the right option leading at 43%).
  - **Skip Question**: Skips the current question and awards its prize value.
- **Life System**: Players are allowed up to **2 wrong answers** before the game ends.
- **Score Persistence**: Automatically logs player names and final winnings to `scores.txt` using C file handling.
- **Interactive Menu**: Start Game, View Rules, and View Prize Table options.

---

## Prize Table

| Level | Question Tier | Prize (Rs.) |
| :---: | :---: | :---: |
| 1 | Basic | Rs. 1,000 |
| 2 | Basic | Rs. 5,000 |
| 3 | Basic | Rs. 10,000 |
| 4 | Intermediate | Rs. 25,000 |
| 5 | Intermediate | Rs. 50,000 |
| 6 | Intermediate | Rs. 100,000 |
| 7 | Intermediate | Rs. 100,000 |
| 8 | Advanced | Rs. 500,000 |
| 9 | Advanced | Rs. 750,000 |
| 10 | FINAL | Rs. 1,000,000 |

---

## Concepts Used

- `typedef struct` for organizing quiz items and contestant data
- Arrays & Strings
- Pointers (`->` operator and pass-by-reference)
- Functions & Modular programming
- Control Flow (`for`, `while`, `switch-case`, `if-else`)
- File Handling (`fopen`, `fprintf`, `fclose`)

---

## How to Run

### Prerequisites
- A C compiler such as **GCC** (MinGW on Windows, or built-in GCC on Linux/macOS).

### Compilation & Execution

1. Clone the repository:
   ```bash
   git clone [https://github.com/YOUR-USERNAME/YOUR-REPO-NAME.git](https://github.com/YOUR-USERNAME/YOUR-REPO-NAME.git)
   cd YOUR-REPO-NAME