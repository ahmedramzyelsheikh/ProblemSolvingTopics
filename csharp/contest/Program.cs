using System;
using System.IO;
using System.Text;

public static class Program
{
    public static void Main()
    {
        var input = new Reader(Console.OpenStandardInput());
        using var output = new StreamWriter(Console.OpenStandardOutput(), new UTF8Encoding(false), 1 << 16);
        var tests = 1;
        while (tests-- > 0) Solve(input, output);
    }

    private static void Solve(Reader input, StreamWriter output)
    {
        var n = input.NextInt();
        long sum = 0;
        for (var i = 0; i < n; i++) sum += input.NextLong();
        output.WriteLine(sum);
    }

    private sealed class Reader(Stream stream)
    {
        private readonly byte[] _buffer = new byte[1 << 16];
        private int _length;
        private int _position;

        public int NextInt() => (int)NextLong();

        public long NextLong()
        {
            var c = Read();
            while (c is not -1 and <= ' ') c = Read();
            var negative = c == '-';
            if (negative) c = Read();
            long value = 0;
            while (c is >= '0' and <= '9')
            {
                value = value * 10 - (c - '0');
                c = Read();
            }
            return negative ? value : -value;
        }

        public string NextToken()
        {
            var c = Read();
            while (c is not -1 and <= ' ') c = Read();
            var builder = new StringBuilder();
            while (c > ' ')
            {
                builder.Append((char)c);
                c = Read();
            }
            return builder.ToString();
        }

        private int Read()
        {
            if (_position == _length)
            {
                _length = stream.Read(_buffer, 0, _buffer.Length);
                _position = 0;
                if (_length <= 0) return -1;
            }
            return _buffer[_position++];
        }
    }
}
