import sys
from collections import Counter

#argv[1]  empty .clang-format file for write
#argv[2]  general .clang-format file
#argv[3]  break parentheses .clang-format file
#argv[4]  egypt parentheses .clang-format file
#argv[5:] files for fotmatting

CONTROL_KEYWORDS = {'if', 'else', 'for', 'while', 'do', 'switch', 'try', 'catch'}
TYPE_KEYWORDS = {'class', 'struct', 'union', 'enum', 'namespace'}
TRIGGER_KEYWORDS = CONTROL_KEYWORDS | TYPE_KEYWORDS

def tokenize(text):
  """Yield (kind, value, line) for identifiers and single-char punctuation.

  Comments, string/char literals (including C++11 raw strings)
  and preprocessor directives are skipped, so they can't produce
  false matches on 'if', 'do', '{' and so on.
  """
  i, n = 0, len(text)
  line = 1
  at_line_start = True

  while i < n:
    c = text[i]

    if c == '\n':
      line += 1
      i += 1
      at_line_start = True
      continue
    if c in ' \t\r\f\v':
      i += 1
      continue

    # Preprocessor directive: '#' is the first non-space char on the line.
    if c == '#' and at_line_start:
      while i < n:
        if text[i] == '\n':
          j = i - 1
          while j >= 0 and text[j] in ' \t\r':
            j -= 1
          i += 1
          line += 1
          if j >= 0 and text[j] == '\\':
            continue # line continuation
          break
        i += 1
      at_line_start = True
      continue
    at_line_start = False

    # Line comment
    if text.startswith('//', i):
      while i < n and text[i] != '\n':
        i += 1
      continue

    # Block comment
    if text.startswith('/*', i):
      end = text.find('*/', i + 2)
      end = n if end == -1 else end + 2
      line += text.count('\n', i, end)
      i = end
      continue

    # Raw string literal: R"delim(...)delim"
    if c == '"' and i > 0 and text[i - 1] == 'R':
      j = i + 1
      while j < n and text[j] not in '(\n':
        j += 1
      if j < n and text[j] == '(':
        delim = text[i + 1:j]
        closer = ')' + delim + '"'
        k = text.find(closer, j + 1)
        k = n if k == -1 else k + len(closer)
        line += text.count('\n', i, k)
        i = k
        continue

    # Regular string / char literal
    if c in '"\'':
      quote = c
      j = i + 1
      while j < n:
        if text[j] == '\\':
          j += 2
          continue
        if text[j] == quote:
          j += 1
          break
        if text[j] == '\n' and quote == '"':
          break # unterminated string
        j += 1
      line += text.count('\n', i, j)
      i = j
      continue

    # Identifier / keyword
    if c.isalpha() or c == '_':
      j = i
      while j < n and (text[j].isalnum() or text[j] == '_'):
        j += 1
      yield ('id', text[i:j], line)
      i = j
      continue

    yield ('p', c, line)
    i += 1

def analyze(paths):
  """Return Counter {(keyword, style): count}, style in {'same', 'new'}."""
  counts = Counter()

  for path in paths:
    try:
      with open(path, 'r', encoding='utf-8', errors='replace') as f:
        text = f.read()
    except OSError as e:
      print(f'warning: cannot read {path}: {e}', file=sys.stderr)
      continue

    tokens = list(tokenize(text))
    i = 0
    while i < len(tokens):
      kind, val, _ = tokens[i]
      if kind != 'id' or val not in TRIGGER_KEYWORDS:
        i += 1
        continue

      # Look ahead for the opening brace of this construct.
      # Track () and [] nesting so we skip e.g. 'if (a[b]) {'.
      depth = 0
      brace_idx = None
      for j in range(i + 1, len(tokens)):
        k2, v2, _ = tokens[j]
        if k2 != 'p':
          continue
        if v2 in '([':
          depth += 1
        elif v2 in ')]':
          depth -= 1
        elif v2 == '{' and depth == 0:
          brace_idx = j
          break
        elif v2 == ';' and depth == 0:
          # forward declaration / no body (e.g. 'class X;')
          break

      if brace_idx is None:
        i += 1
        continue

      prev_line  = tokens[brace_idx - 1][2]
      brace_line = tokens[brace_idx][2]
      style = 'same' if brace_line == prev_line else 'new'
      counts[(val, style)] += 1

      # Skip past the body-opening '{' so nested/duplicated
      # keywords in the same header (e.g. 'else if') aren't double-counted.
      i = brace_idx + 1

  return counts


def find_parentheses_style() -> int:
  paths = sys.argv[5:]
  if not paths:
    return 0

  counts = analyze(paths)
  same = sum(v for (_, s), v in counts.items() if s == 'same')
  new = sum(v for (_, s), v in counts.items() if s == 'new')

  # Positive -> Allman, negative -> K&R, zero -> tie (Allman).
  return new - same


def add_need_style():
  files = sys.argv
  with open(files[1], 'w') as format_write,   \
        open(files[2], 'r') as format_general, \
        open(files[3], 'r') as format_break,   \
        open(files[4], 'r') as format_egypt:

    for line in format_general:
      format_write.write(line)
      if 'BraceWrapping' in line:
        break

    score = find_parentheses_style()
    style_file = format_break if score >= 0 else format_egypt

    for line in style_file:
      if 'BraceWrapping' in line:
        break
    format_write.write(style_file.read())
    format_write.write(format_general.read())

def main():
  RED = '\033[1;31m'
  RESET = '\033[0m'

  if len(sys.argv) <= 5:
    print(f'{RED}error:{RESET} no files for formatting')
    return 0

  add_need_style()

if __name__ == "__main__":
    main()
