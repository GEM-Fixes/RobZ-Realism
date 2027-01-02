"""A small reader for the text files of the engine (map, .mi, .set, .materials): nested {blocks}.

A Block keeps where it stands in the text, so a file can be changed in place and the rest stays as it is.
"""
import re

TOKEN = re.compile(r'"(?:[^"\\]|\\.)*"|;[^\n]*|\(|\)|\{|\}|[^\s{}();"]+')


class Block(list):
    """`self[0]` is the name; the rest are words (str) and Blocks. start..end is the text with its braces."""
    __slots__ = ('start', 'end', 'round')

    def blocks(self, name=None):
        return [b for b in self if isinstance(b, Block) and (name is None or b.name() == name)]

    def first(self, name):
        found = self.blocks(name)
        return found[0] if found else None

    def name(self):
        return self[0].lower() if self and isinstance(self[0], str) else ''

    def words(self):
        return [w for w in self[1:] if isinstance(w, str)]

    def numbers(self):
        return [float(w) for w in self.words()]


def parse(text):
    """The blocks at the top of a text. Raises ValueError when braces do not match."""
    top = Block()
    top.start, top.end, top.round = 0, len(text), False
    stack = [top]
    for match in TOKEN.finditer(text):
        token = match.group()
        if token[0] == ';':
            continue
        if token in '{(':
            block = Block()
            block.start, block.end, block.round = match.start(), None, token == '('
            stack[-1].append(block)
            stack.append(block)
        elif token in '})':
            block = stack.pop()
            if not stack or block.round != (token == ')'):
                raise ValueError('braces do not match at %d' % match.start())
            block.end = match.end()
        else:
            stack[-1].append(token.strip('"') if token[0] == '"' else token)
    if len(stack) != 1:
        raise ValueError('an open brace at %d' % stack[-1].start)
    return top


def load(path):
    text = open(path, encoding='latin-1', newline='').read()
    return text, parse(text)
