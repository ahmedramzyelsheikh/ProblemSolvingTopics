using System.Text;
using ProblemSolving.Algorithms.Foundations;

namespace ProblemSolving.Algorithms.Tests.Foundations;

public class FastReaderTests
{
    private static FastReader ReaderOf(string content) => new(new MemoryStream(Encoding.ASCII.GetBytes(content)));

    [Fact]
    public void ReadsNumbersAndTokensAcrossWhitespace()
    {
        var reader = ReaderOf("  3\n-12 abc\r\n\t9223372036854775807 -9223372036854775808\n");
        Assert.Equal(3, reader.NextInt());
        Assert.Equal(-12, reader.NextLong());
        Assert.Equal("abc", reader.NextToken());
        Assert.Equal(long.MaxValue, reader.NextLong());
        Assert.Equal(long.MinValue, reader.NextLong());
        Assert.False(reader.HasNext());
        Assert.Throws<EndOfStreamException>(() => reader.NextLong());
    }

    [Fact]
    public void HandlesInputLargerThanItsBuffer()
    {
        var builder = new StringBuilder();
        long expected = 0;
        for (var i = 1; i <= 100_000; i++)
        {
            builder.Append(i).Append(i % 10 == 0 ? '\n' : ' ');
            expected += i;
        }
        var reader = ReaderOf(builder.ToString());
        long sum = 0;
        while (reader.HasNext()) sum += reader.NextLong();
        Assert.Equal(expected, sum);
    }
}
