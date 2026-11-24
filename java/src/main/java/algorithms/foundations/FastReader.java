package algorithms.foundations;

import java.io.EOFException;
import java.io.IOException;
import java.io.InputStream;
import java.io.UncheckedIOException;

public final class FastReader {

    private static final int BUFFER_SIZE = 1 << 16;
    private final InputStream stream;
    private final byte[] buffer = new byte[BUFFER_SIZE];
    private int length;
    private int position;

    public FastReader(InputStream stream) {
        this.stream = stream;
    }

    public boolean hasNext() {
        skipSpaces();
        return peek() != -1;
    }

    public long nextLong() {
        skipSpaces();
        int c = read();
        if (c == -1) throw endOfInput();
        boolean negative = false;
        if (c == '-') {
            negative = true;
            c = read();
        }
        if (c < '0' || c > '9') throw new NumberFormatException("expected a digit");
        long value = 0;
        while (c >= '0' && c <= '9') {
            value = value * 10 - (c - '0');
            c = read();
        }
        return negative ? value : -value;
    }

    public int nextInt() {
        return (int) nextLong();
    }

    public String next() {
        skipSpaces();
        if (peek() == -1) throw endOfInput();
        StringBuilder builder = new StringBuilder();
        while (peek() > ' ') builder.append((char) read());
        return builder.toString();
    }

    private int peek() {
        if (position == length) {
            try {
                length = stream.read(buffer, 0, BUFFER_SIZE);
            } catch (IOException e) {
                throw new UncheckedIOException(e);
            }
            position = 0;
            if (length <= 0) {
                length = 0;
                return -1;
            }
        }
        return buffer[position] & 0xFF;
    }

    private int read() {
        int c = peek();
        if (c != -1) position++;
        return c;
    }

    private void skipSpaces() {
        while (true) {
            int c = peek();
            if (c == -1 || c > ' ') return;
            position++;
        }
    }

    private static UncheckedIOException endOfInput() {
        return new UncheckedIOException(new EOFException("unexpected end of input"));
    }
}
