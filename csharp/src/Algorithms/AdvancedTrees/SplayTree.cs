namespace ProblemSolving.Algorithms.AdvancedTrees;

public sealed class SplayTree
{
    private readonly List<long> _key = [0];
    private readonly List<int> _left = [0];
    private readonly List<int> _right = [0];
    private readonly List<int> _parent = [0];
    private readonly List<int> _size = [0];
    private int _root;

    public int Count => _size[_root];

    public bool Contains(long key)
    {
        var x = Find(key);
        return x != 0 && _key[x] == key;
    }

    public bool Add(long key)
    {
        if (_root == 0)
        {
            _root = Create(key, 0);
            return true;
        }
        var x = _root;
        while (true)
        {
            if (key == _key[x])
            {
                Splay(x);
                return false;
            }
            var next = key < _key[x] ? _left[x] : _right[x];
            if (next == 0)
            {
                var fresh = Create(key, x);
                if (key < _key[x]) _left[x] = fresh;
                else _right[x] = fresh;
                Splay(fresh);
                return true;
            }
            x = next;
        }
    }

    public bool Remove(long key)
    {
        var x = Find(key);
        if (x == 0 || _key[x] != key) return false;
        int left = _left[x], right = _right[x];
        if (left != 0) _parent[left] = 0;
        if (right != 0) _parent[right] = 0;
        if (left == 0)
        {
            _root = right;
            return true;
        }
        var m = left;
        while (_right[m] != 0) m = _right[m];
        _root = left;
        Splay(m);
        _right[m] = right;
        if (right != 0) _parent[right] = m;
        Pull(m);
        return true;
    }

    public long CountLess(long key)
    {
        long result = 0;
        int x = _root, last = 0;
        while (x != 0)
        {
            last = x;
            if (_key[x] < key)
            {
                result += _size[_left[x]] + 1;
                x = _right[x];
            }
            else
            {
                x = _left[x];
            }
        }
        if (last != 0) Splay(last);
        return result;
    }

    public long Kth(int k)
    {
        if (k < 0 || k >= Count) throw new ArgumentOutOfRangeException(nameof(k));
        var x = _root;
        while (true)
        {
            var leftSize = _size[_left[x]];
            if (k < leftSize)
            {
                x = _left[x];
            }
            else if (k == leftSize)
            {
                Splay(x);
                return _key[x];
            }
            else
            {
                k -= leftSize + 1;
                x = _right[x];
            }
        }
    }

    public long? LowerBound(long key)
    {
        int x = _root, last = 0, best = 0;
        while (x != 0)
        {
            last = x;
            if (_key[x] >= key)
            {
                best = x;
                x = _left[x];
            }
            else
            {
                x = _right[x];
            }
        }
        if (last != 0) Splay(last);
        return best == 0 ? null : _key[best];
    }

    private int Create(long key, int parent)
    {
        _key.Add(key);
        _left.Add(0);
        _right.Add(0);
        _parent.Add(parent);
        _size.Add(1);
        return _key.Count - 1;
    }

    private int Find(long key)
    {
        int x = _root, last = 0;
        while (x != 0)
        {
            last = x;
            if (key == _key[x]) break;
            x = key < _key[x] ? _left[x] : _right[x];
        }
        if (last != 0) Splay(last);
        return last;
    }

    private void Pull(int x) => _size[x] = 1 + _size[_left[x]] + _size[_right[x]];

    private void Rotate(int x)
    {
        int p = _parent[x], g = _parent[p];
        if (_left[p] == x)
        {
            _left[p] = _right[x];
            if (_right[x] != 0) _parent[_right[x]] = p;
            _right[x] = p;
        }
        else
        {
            _right[p] = _left[x];
            if (_left[x] != 0) _parent[_left[x]] = p;
            _left[x] = p;
        }
        _parent[p] = x;
        _parent[x] = g;
        if (g != 0)
        {
            if (_left[g] == p) _left[g] = x;
            else _right[g] = x;
        }
        Pull(p);
        Pull(x);
    }

    private void Splay(int x)
    {
        while (_parent[x] != 0)
        {
            int p = _parent[x], g = _parent[p];
            if (g != 0) Rotate((_left[g] == p) == (_left[p] == x) ? p : x);
            Rotate(x);
        }
        _root = x;
    }
}
