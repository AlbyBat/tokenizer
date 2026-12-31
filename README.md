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
g++ -std=c++17 -Wall -Wextra -O2 -o main main.cpp tokenizer.cpp
```
 
The program has three commands.
 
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

### Decode

```bash
./main decode <tokenFile> <rulesFile>
```

Reads token IDs separated by whitespace and prints the original text. Use the same rules file used for encoding.

```bash
./main decode tokens.txt rules.txt
```

In Windows PowerShell, save the tokens with `| Set-Content -Encoding ascii tokens.txt`, because `>` may write UTF-16.
 
## Rules file
 
Each line holds one rule, in the order it was learned: the two tokens of the pair, followed by the new token ID.
 
```
97 97 256
97 98 257
256 257 258
```
 
## Code overview
 
| File | Content |
|------|---------|
| `tokenizer.h` | Declarations and the `Tokenizer` class |
| `tokenizer.cpp` | Training, encoding, decoding and file handling |
| `main.cpp` | Command line interface |
 
| Function | Purpose |
|----------|---------|
| `toTokens` | Converts text into byte tokens |
| `countPairs` | Counts adjacent token pairs |
| `mergePair` | Replaces every occurrence of a pair with a new token |
| `train` | Learns the merge rules from a token sequence |
| `Tokenizer::Tokenizer` | Validates the rules and builds the vocabulary and the merge table |
| `Tokenizer::encode` | Encodes text using the learned rules |
| `Tokenizer::decode` | Converts tokens back into text |
| `readFile` | Reads a whole file into a string |
| `saveRules` | Writes the rules to a file |
| `loadRules` | Reads the rules back from a file |
 
## How encoding works
 
A first version applied the rules one at a time, scanning the whole text once per rule. The current one only looks at the pairs that are actually present:
 
- tokens are kept in a doubly linked list (two index vectors, `prev` and `next`), so two tokens can be merged without rebuilding the sequence;
- a hash table maps each pair to its new token ID;
- a priority queue returns the pair whose rule was learned first, and the leftmost one on ties;
- after a merge, only the two new pairs around it are added to the queue, and outdated entries are skipped.
 
The output is the same as that of the first version.
 
## Performance
 
Measured on an Intel Core i7-8565U with GCC 13.2 and `-O2`, on a file of about 1.1 MB. Times cover encoding only, without reading or writing files.
 
| Merges | One pass per rule | Priority queue | Speedup |
|--------|-------------------|----------------|---------|
| 200 | 758 ms | 395 ms | 1.9x |
| 1000 | 2532 ms | 695 ms | 3.6x |
 
The test file is a short Italian text repeated many times, so these numbers are useful to compare the two versions, not as general throughput benchmark.
 
## Design notes
 
- **Working on bytes** means any input can be encoded, including accented letters and emoji, without an "unknown" token.
- **Merge order matters.** A rule can use tokens created by earlier rules, so the rules are learned and applied in order.
- **Ties are deterministic.** If two pairs are equally frequent during training, the one with the lower token IDs wins, so the same input always gives the same rules.
- **The vocabulary is built once,** when the `Tokenizer` is created. A rules file with inconsistent IDs is rejected with an error.
 
## Limitations
 
- Training recounts all pairs from scratch at every merge, which is simple but slow on large texts.
- The whole text is processed at once and on a single thread.
 
## Possible next steps
 
- Add unit tests
- Update pair counts incrementally to speed up training
- Split the text into chunks and cache the ones already encoded
 