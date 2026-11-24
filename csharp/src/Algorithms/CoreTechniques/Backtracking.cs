using System.Numerics;
using System.Text;

namespace ProblemSolving.Algorithms.CoreTechniques;

public static class Backtracking
{
    public static List<List<long>> Subsets(IReadOnlyList<long> a)
    {
        var result = new List<List<long>>();
        var path = new List<long>();
        Visit(0);
        return result;

        void Visit(int index)
        {
            if (index == a.Count)
            {
                result.Add([.. path]);
                return;
            }
            Visit(index + 1);
            path.Add(a[index]);
            Visit(index + 1);
            path.RemoveAt(path.Count - 1);
        }
    }

    public static List<string> UniquePermutations(string s)
    {
        var chars = s.ToCharArray();
        Array.Sort(chars);
        var result = new List<string>();
        var used = new bool[chars.Length];
        var path = new StringBuilder();
        Visit();
        return result;

        void Visit()
        {
            if (path.Length == chars.Length)
            {
                result.Add(path.ToString());
                return;
            }
            for (var i = 0; i < chars.Length; i++)
            {
                if (used[i] || (i > 0 && chars[i] == chars[i - 1] && !used[i - 1])) continue;
                used[i] = true;
                path.Append(chars[i]);
                Visit();
                path.Length--;
                used[i] = false;
            }
        }
    }

    public static List<List<int>> Combinations(int n, int k)
    {
        if (k < 0 || k > n) throw new ArgumentOutOfRangeException(nameof(k), "Need 0 <= k <= n.");
        var result = new List<List<int>>();
        var path = new List<int>();
        Visit(1);
        return result;

        void Visit(int next)
        {
            if (path.Count == k)
            {
                result.Add([.. path]);
                return;
            }
            var stillNeeded = k - path.Count;
            for (var value = next; value <= n - stillNeeded + 1; value++)
            {
                path.Add(value);
                Visit(value + 1);
                path.RemoveAt(path.Count - 1);
            }
        }
    }

    public static List<List<long>> CombinationSum(IEnumerable<long> candidates, long target)
    {
        var values = candidates.ToList();
        if (values.Any(c => c <= 0)) throw new ArgumentException("Candidates must be positive.", nameof(candidates));
        var sorted = values.Distinct().Order().ToArray();
        var result = new List<List<long>>();
        var path = new List<long>();
        Visit(0, target);
        return result;

        void Visit(int start, long remaining)
        {
            if (remaining == 0)
            {
                result.Add([.. path]);
                return;
            }
            for (var i = start; i < sorted.Length && sorted[i] <= remaining; i++)
            {
                path.Add(sorted[i]);
                Visit(i, remaining - sorted[i]);
                path.RemoveAt(path.Count - 1);
            }
        }
    }

    public static long CountQueens(IReadOnlyList<string> board)
    {
        var n = board.Count;
        if (n > 20) throw new ArgumentException("Board too large.", nameof(board));
        var freeColumns = new uint[n];
        for (var r = 0; r < n; r++)
        {
            if (board[r].Length != n) throw new ArgumentException("Board must be square.", nameof(board));
            for (var c = 0; c < n; c++)
                if (board[r][c] == '.') freeColumns[r] |= 1u << c;
        }
        return Count(0, 0, 0, 0);

        long Count(int row, uint columns, ulong diagonals, ulong antiDiagonals)
        {
            if (row == n) return 1;
            long count = 0;
            var options = freeColumns[row] & ~columns;
            while (options != 0)
            {
                var bit = options & (~options + 1);
                options ^= bit;
                var column = BitOperations.TrailingZeroCount(bit);
                var d = 1UL << (row + column);
                var ad = 1UL << (row + n - 1 - column);
                if ((diagonals & d) != 0 || (antiDiagonals & ad) != 0) continue;
                count += Count(row + 1, columns | bit, diagonals | d, antiDiagonals | ad);
            }
            return count;
        }
    }

    public static bool SolveSudoku(int[,] grid)
    {
        var copy = (int[,])grid.Clone();
        var rows = new int[9];
        var columns = new int[9];
        var boxes = new int[9];
        for (var r = 0; r < 9; r++)
        {
            for (var c = 0; c < 9; c++)
            {
                var value = copy[r, c];
                if (value is < 0 or > 9) return false;
                if (value == 0) continue;
                var bit = 1 << value;
                if (((rows[r] | columns[c] | boxes[Box(r, c)]) & bit) != 0) return false;
                Place(r, c, value);
            }
        }
        if (!Search()) return false;
        Array.Copy(copy, grid, copy.Length);
        return true;

        static int Box(int r, int c) => r / 3 * 3 + c / 3;

        void Place(int r, int c, int value)
        {
            var bit = 1 << value;
            copy[r, c] = value;
            rows[r] |= bit;
            columns[c] |= bit;
            boxes[Box(r, c)] |= bit;
        }

        void Remove(int r, int c, int value)
        {
            var bit = 1 << value;
            copy[r, c] = 0;
            rows[r] &= ~bit;
            columns[c] &= ~bit;
            boxes[Box(r, c)] &= ~bit;
        }

        bool Search()
        {
            int bestR = -1, bestC = -1, bestOptions = 0, bestCount = 10;
            for (var r = 0; r < 9; r++)
            {
                for (var c = 0; c < 9; c++)
                {
                    if (copy[r, c] != 0) continue;
                    var options = ~(rows[r] | columns[c] | boxes[Box(r, c)]) & 0x3FE;
                    var count = BitOperations.PopCount((uint)options);
                    if (count < bestCount)
                    {
                        (bestR, bestC, bestOptions, bestCount) = (r, c, options, count);
                    }
                }
            }
            if (bestR < 0) return true;
            for (var value = 1; value <= 9; value++)
            {
                if ((bestOptions & (1 << value)) == 0) continue;
                Place(bestR, bestC, value);
                if (Search()) return true;
                Remove(bestR, bestC, value);
            }
            return false;
        }
    }

    public static List<(int From, int To)> TowerOfHanoi(int n)
    {
        if (n is < 0 or > 25) throw new ArgumentOutOfRangeException(nameof(n), "Need 0 <= n <= 25.");
        var moves = new List<(int, int)>();
        Move(n, 1, 3, 2);
        return moves;

        void Move(int disks, int from, int to, int via)
        {
            if (disks == 0) return;
            Move(disks - 1, from, via, to);
            moves.Add((from, to));
            Move(disks - 1, via, to, from);
        }
    }
}
