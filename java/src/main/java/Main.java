import java.io.BufferedOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.PrintWriter;

public class Main {

    public static void main(String[] args) throws IOException {
        Reader in = new Reader(System.in);
        PrintWriter out = new PrintWriter(new BufferedOutputStream(System.out, 1 << 16));
        int tests = 1;
        while (tests-- > 0) solve(in, out);
        out.flush();
    }

    static void solve(Reader in, PrintWriter out) throws IOException {
        int n = in.nextInt();
        long sum = 0;
        for (int i = 0; i < n; i++) sum += in.nextLong();
        out.println(sum);
    }

    static final class Reader {
        private final InputStream stream;
        private final byte[] buffer = new byte[1 << 16];
        private int length;
        private int position;

        Reader(InputStream stream) {
            this.stream = stream;
        }

        int nextInt() throws IOException {
            return (int) nextLong();
        }

        long nextLong() throws IOException {
            int c = read();
            while (c != -1 && c <= ' ') c = read();
            boolean negative = c == '-';
            if (negative) c = read();
            long value = 0;
            while (c >= '0' && c <= '9') {
                value = value * 10 - (c - '0');
                c = read();
            }
            return negative ? value : -value;
        }

        String next() throws IOException {
            int c = read();
            while (c != -1 && c <= ' ') c = read();
            StringBuilder builder = new StringBuilder();
            while (c > ' ') {
                builder.append((char) c);
                c = read();
            }
            return builder.toString();
        }

        private int read() throws IOException {
            if (position == length) {
                length = stream.read(buffer, 0, buffer.length);
                position = 0;
                if (length <= 0) return -1;
            }
            return buffer[position++];
        }
    }
}
