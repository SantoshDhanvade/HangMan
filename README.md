# HangMan

Simple console Hangman game in C++.

Features
- Easy / Medium / Hard word pools
- Random word selection from chosen pool
- Single-letter guessing with a limited number of wrong attempts

Build
```bash
g++ HangMan.cpp -o HangMan.exe
```

Run
```bash
./HangMan.exe
```

Notes
- This repository expects a standard GitHub remote. To push, configure authentication (SSH key or GitHub CLI). Example remote URL:
- `https://github.com/SantoshDhanvade/HangMan.git`

Usage
- Choose difficulty (Easy/Medium/Hard) when prompted.
- Enter single letters to guess the word.
- You have 6 wrong attempts by default.
 - Type `?` to reveal a hint character. Maximum hints = floor(word_length/3) with minima:
	 - Easy: minimum 2 hints
	 - Medium: minimum 2 hints
	 - Hard: minimum 1 hint
 - Lives/chances depend on difficulty and word length:
	 - Easy: `n * 3`
	 - Medium: `(n - 1) * 3` (minimum 1)
	 - Hard: `n * 2` (minimum 1)

Contact
- Santosh Dhanvade
