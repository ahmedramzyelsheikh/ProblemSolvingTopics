namespace ProblemSolving.Algorithms.LinearDataStructures;

public sealed class DynamicArray<T>
{
    private T[] _data = [];

    public int Count { get; private set; }

    public int Capacity => _data.Length;

    public long TotalMoves { get; private set; }

    public T this[int index]
    {
        get
        {
            CheckIndex(index);
            return _data[index];
        }
        set
        {
            CheckIndex(index);
            _data[index] = value;
        }
    }

    public T Last => Count == 0 ? throw new InvalidOperationException("Empty array.") : _data[Count - 1];

    public void Reserve(int wanted)
    {
        if (wanted <= _data.Length) return;
        var bigger = new T[wanted];
        Array.Copy(_data, bigger, Count);
        TotalMoves += Count;
        _data = bigger;
    }

    public void Add(T value)
    {
        if (Count == _data.Length) Reserve(_data.Length == 0 ? 1 : _data.Length * 2);
        _data[Count++] = value;
    }

    public void RemoveLast()
    {
        if (Count == 0) throw new InvalidOperationException("Empty array.");
        _data[--Count] = default!;
    }

    public void Insert(int index, T value)
    {
        if (index < 0 || index > Count) throw new ArgumentOutOfRangeException(nameof(index));
        if (Count == _data.Length) Reserve(_data.Length == 0 ? 1 : _data.Length * 2);
        Array.Copy(_data, index, _data, index + 1, Count - index);
        _data[index] = value;
        Count++;
    }

    public void RemoveAt(int index)
    {
        CheckIndex(index);
        Array.Copy(_data, index + 1, _data, index, Count - index - 1);
        _data[--Count] = default!;
    }

    public void Clear()
    {
        Array.Clear(_data, 0, Count);
        Count = 0;
    }

    private void CheckIndex(int index)
    {
        if (index < 0 || index >= Count) throw new ArgumentOutOfRangeException(nameof(index));
    }
}

public static class ArrayTechniques
{
    public static void RotateLeft(long[] a, int k)
    {
        if (a.Length == 0) return;
        k %= a.Length;
        Array.Reverse(a, 0, k);
        Array.Reverse(a, k, a.Length - k);
        Array.Reverse(a);
    }

    public static List<long> SpiralOrder(long[][] matrix)
    {
        var result = new List<long>();
        if (matrix.Length == 0 || matrix[0].Length == 0) return result;
        int top = 0, bottom = matrix.Length - 1, left = 0, right = matrix[0].Length - 1;
        while (top <= bottom && left <= right)
        {
            for (var c = left; c <= right; c++) result.Add(matrix[top][c]);
            for (var r = top + 1; r <= bottom; r++) result.Add(matrix[r][right]);
            if (top < bottom)
                for (var c = right - 1; c >= left; c--) result.Add(matrix[bottom][c]);
            if (left < right)
                for (var r = bottom - 1; r > top; r--) result.Add(matrix[r][left]);
            top++;
            bottom--;
            left++;
            right--;
        }
        return result;
    }
}
