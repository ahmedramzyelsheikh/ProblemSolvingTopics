namespace ProblemSolving.Algorithms.Foundations;

public sealed class FastReader(Stream stream)
{
    private const int BufferSize = 1 << 16;
    private readonly byte[] _buffer = new byte[BufferSize];
    private int _length;
    private int _position;

    public bool HasNext()
    {
        SkipSpaces();
        return Peek() != -1;
    }

    public long NextLong()
    {
        SkipSpaces();
        var c = Read();
        if (c == -1) throw new EndOfStreamException("Unexpected end of input.");
        var negative = false;
        if (c == '-')
        {
            negative = true;
            c = Read();
        }
        if (c is < '0' or > '9') throw new FormatException("Expected a digit.");
        long value = 0;
        while (c is >= '0' and <= '9')
        {
            value = value * 10 - (c - '0');
            c = Read();
        }
        return negative ? value : -value;
    }

    public int NextInt() => (int)NextLong();

    public string NextToken()
    {
        SkipSpaces();
        if (Peek() == -1) throw new EndOfStreamException("Unexpected end of input.");
        var builder = new System.Text.StringBuilder();
        while (Peek() > ' ') builder.Append((char)Read());
        return builder.ToString();
    }

    private int Peek()
    {
        if (_position == _length)
        {
            _length = stream.Read(_buffer, 0, BufferSize);
            _position = 0;
            if (_length <= 0)
            {
                _length = 0;
                return -1;
            }
        }
        return _buffer[_position];
    }

    private int Read()
    {
        var c = Peek();
        if (c != -1) _position++;
        return c;
    }

    private void SkipSpaces()
    {
        while (true)
        {
            var c = Peek();
            if (c == -1 || c > ' ') return;
            _position++;
        }
    }
}
