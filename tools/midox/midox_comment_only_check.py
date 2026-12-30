"""Check that a source change is comment-only (MIDox Stage 1).

Usage (from the repository root):
    python3 tools/midox/midox_comment_only_check.py BASE_COMMIT [FILE ...]

For each C/C++ file (default: every *.h/*.cpp changed since BASE_COMMIT), the
file at BASE_COMMIT and the working-tree file are reduced to their code token
streams: comments removed (// and /* */), string and character literals kept
whole, whitespace normalised. The two streams must be identical. Prints one
line per file and "RESULT: PASS" or "RESULT: FAIL". Written for MX-6.
"""
import subprocess, sys


def strip(text):
    """Code with comments removed and whitespace normalised; string and
    character literals are compared exactly (kept apart from the
    whitespace normalisation)."""
    out, literals, i, n = [], [], 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('//', i):
            j = text.find('\n', i)
            i = n if j < 0 else j
            out.append(' ')
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2)
            i = n if j < 0 else j + 2
            out.append(' ')
        elif c == '"' or c == "'":
            # Raw strings are not used in the files checked; plain literals only.
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            literals.append(text[i:j + 1])
            out.append(' \x00 ')
            i = j + 1
        else:
            out.append(c)
            i += 1
    return ' '.join(''.join(out).split()), literals


def main():
    base = sys.argv[1]
    files = sys.argv[2:] or [f for f in subprocess.run(
        ['git', 'diff', '--name-only', base, '--', '*.h', '*.cpp'],
        capture_output=True, text=True, check=True).stdout.split() if f]
    ok = True
    for f in files:
        old = subprocess.run(['git', 'show', f'{base}:{f}'], capture_output=True, text=True).stdout
        new = open(f, encoding='utf-8').read()
        same = strip(old) == strip(new)
        ok &= same
        print(f'{"IDENTICAL" if same else "DIFFERENT"} code tokens: {f}')
    print('RESULT: PASS' if ok and files else 'RESULT: FAIL')
    return 0 if ok and files else 1


if __name__ == '__main__':
    sys.exit(main())
