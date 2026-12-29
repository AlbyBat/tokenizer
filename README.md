# BPE Tokenizer in C++

A small byte level **Byte Pair Encoding (BPE)** tokenizer written from scratch in C++17, using only the standard library.

BPE is the idea behind the tokenizers of many large language models. I built this project to understand how it works by implementing each step myself.

## How it works

1. **Bytes to tokens.** The input text is split into bytes, so the first 256 token IDs (0–255) are the possible byte values.
2. **Training.** The most frequent pair of adjacent tokens is merged into a new token (256, 257, ...). This repeats until the requested number of merges is reached, or until no pair appears at least twice.
3. **Encoding.** The learned merges are applied to new text, in the order they were learned.
4. **Decoding.** Each token is expanded back into the bytes it represents.

## Example

Training on `aaabdaaabac` with 3 merges:

| Step | Merge | New token | Text it represents | Sequence |
|------|-------|-----------|--------------------|----------|
| Start | – | – | – | `97 97 97 98 100 97 97 97 98 97 99` |
| 1 | `97 97` | 256 | `aa` | `256 97 98 100 256 97 98 97 99` |
| 2 | `97 98` | 257 | `ab` | `256 257 100 256 257 97 99` |
| 3 | `256 257` | 258 | `aaab` | `258 100 258 97 99` |

The sequence goes from 11 tokens to 5, and decoding it returns the original text.

## Build and run

You need a compiler with C++17 support. Tested with GCC 13.2 on Windows (MSYS2).

```bash
g++ -std=c++17 -Wall -Wextra -O2 -o main main.cpp
```

The program has two commands.

### Train

```bash
./main train <corpusFile> <numberOfMerges> <rulesFile>
```

Learns the merge rules from the corpus, saves them to the rules file (overwriting it) and prints how many rules were saved.

```bash
./main train corpus.txt 100 rules.txt
```

### Encode

```bash
./main encode <textFile> <rulesFile>
```

Loads the saved rules, encodes the text file without training again and prints the token IDs, separated by spaces. Only the tokens go to standard output, so they can be redirected to a file.

```bash
./main encode text.txt rules.txt > tokens.txt
```

The exit code is `0` on success and `1` on wrong arguments or errors.

## Rules file

Each line holds one rule, in the order it was learned: the two tokens of the pair, followed by the new token ID.

```
97 97 256
97 98 257
256 257 258
```

## Code overview

Everything is in `main.cpp`:

| Function | Purpose |
|----------|---------|
| `toTokens` | Converts text into byte tokens |
| `countPairs` | Counts adjacent token pairs |
| `mergePair` | Replaces every occurrence of a pair with a new token |
| `train` | Learns the merge rules from a token sequence |
| `encode` | Encodes text using the learned rules |
| `decode` | Converts tokens back into text |
| `readFile` | Reads a whole file into a string |
| `saveRules` | Writes the rules to a file |
| `loadRules` | Reads the rules back from a file |

## Design notes

- **Working on bytes** means any input can be encoded, including accented letters and emoji, without an "unknown" token.
- **Merge order matters.** A rule can use tokens created by earlier rules, so the rules are stored in a list and applied in sequence.
- **Ties are deterministic.** If two pairs are equally frequent, the one with the lower token IDs wins, so the same input always gives the same rules.

## Limitations

- There is no command to decode tokens back into text yet.
- The token IDs in a rules file are not validated when loading.
- Pairs are recounted from scratch at every merge, which is simple but slow on large texts.

## Possible next steps

- Add a `decode` command
- Add unit tests
- Update pair counts incrementally to speed up training
