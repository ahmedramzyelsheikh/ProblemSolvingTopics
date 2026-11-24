package algorithms.foundations;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.io.ByteArrayInputStream;
import java.io.UncheckedIOException;
import java.nio.charset.StandardCharsets;
import org.junit.jupiter.api.Test;

class FastReaderTest {

    private static FastReader readerOf(String content) {
        return new FastReader(new ByteArrayInputStream(content.getBytes(StandardCharsets.US_ASCII)));
    }

    @Test
    void readsNumbersAndTokensAcrossWhitespace() {
        FastReader reader = readerOf("  3\n-12 abc\r\n\t9223372036854775807 -9223372036854775808\n");
        assertEquals(3, reader.nextInt());
        assertEquals(-12, reader.nextLong());
        assertEquals("abc", reader.next());
        assertEquals(Long.MAX_VALUE, reader.nextLong());
        assertEquals(Long.MIN_VALUE, reader.nextLong());
        assertFalse(reader.hasNext());
        assertThrows(UncheckedIOException.class, reader::nextLong);
    }

    @Test
    void handlesInputLargerThanItsBuffer() {
        StringBuilder builder = new StringBuilder();
        long expected = 0;
        for (int i = 1; i <= 100_000; i++) {
            builder.append(i).append(i % 10 == 0 ? '\n' : ' ');
            expected += i;
        }
        FastReader reader = readerOf(builder.toString());
        long sum = 0;
        while (reader.hasNext()) sum += reader.nextLong();
        assertEquals(expected, sum);
    }
}
