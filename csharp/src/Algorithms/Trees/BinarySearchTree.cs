namespace ProblemSolving.Algorithms.Trees;

public sealed class BinarySearchTree
{
    private readonly List<Node> _nodes = [];
    private readonly Stack<int> _free = new();
    private int _root = -1;

    public int Count { get; private set; }

    public bool Insert(long key)
    {
        var parent = -1;
        var u = _root;
        while (u >= 0)
        {
            if (key == _nodes[u].Key) return false;
            parent = u;
            u = key < _nodes[u].Key ? _nodes[u].Left : _nodes[u].Right;
        }
        var created = Allocate(key);
        if (parent < 0) _root = created;
        else if (key < _nodes[parent].Key) _nodes[parent].Left = created;
        else _nodes[parent].Right = created;
        Count++;
        return true;
    }

    public bool Contains(long key)
    {
        var u = _root;
        while (u >= 0)
        {
            if (key == _nodes[u].Key) return true;
            u = key < _nodes[u].Key ? _nodes[u].Left : _nodes[u].Right;
        }
        return false;
    }

    public bool Remove(long key)
    {
        var parent = -1;
        var u = _root;
        while (u >= 0 && _nodes[u].Key != key)
        {
            parent = u;
            u = key < _nodes[u].Key ? _nodes[u].Left : _nodes[u].Right;
        }
        if (u < 0) return false;
        var target = _nodes[u];
        if (target.Left >= 0 && target.Right >= 0)
        {
            var successorParent = u;
            var successor = target.Right;
            while (_nodes[successor].Left >= 0)
            {
                successorParent = successor;
                successor = _nodes[successor].Left;
            }
            target.Key = _nodes[successor].Key;
            parent = successorParent;
            u = successor;
        }
        var removed = _nodes[u];
        var child = removed.Left >= 0 ? removed.Left : removed.Right;
        if (parent < 0) _root = child;
        else if (_nodes[parent].Left == u) _nodes[parent].Left = child;
        else _nodes[parent].Right = child;
        _free.Push(u);
        Count--;
        return true;
    }

    public long? LowerBound(long key)
    {
        long? best = null;
        var u = _root;
        while (u >= 0)
        {
            if (_nodes[u].Key >= key)
            {
                best = _nodes[u].Key;
                u = _nodes[u].Left;
            }
            else
            {
                u = _nodes[u].Right;
            }
        }
        return best;
    }

    public List<long> SortedKeys()
    {
        var keys = new List<long>();
        var pending = new Stack<int>();
        var u = _root;
        while (u >= 0 || pending.Count > 0)
        {
            while (u >= 0)
            {
                pending.Push(u);
                u = _nodes[u].Left;
            }
            u = pending.Pop();
            keys.Add(_nodes[u].Key);
            u = _nodes[u].Right;
        }
        return keys;
    }

    public int Height()
    {
        var best = 0;
        var pending = new Stack<(int Node, int Depth)>();
        if (_root >= 0) pending.Push((_root, 1));
        while (pending.Count > 0)
        {
            var (u, depth) = pending.Pop();
            best = Math.Max(best, depth);
            if (_nodes[u].Left >= 0) pending.Push((_nodes[u].Left, depth + 1));
            if (_nodes[u].Right >= 0) pending.Push((_nodes[u].Right, depth + 1));
        }
        return best;
    }

    public static bool IsValid(BinaryTree tree, IReadOnlyList<long> value)
    {
        var order = TreeTraversal.Inorder(tree);
        for (var i = 1; i < order.Count; i++)
            if (value[order[i - 1]] >= value[order[i]]) return false;
        return true;
    }

    private int Allocate(long key)
    {
        if (_free.Count > 0)
        {
            var index = _free.Pop();
            _nodes[index] = new Node(key);
            return index;
        }
        _nodes.Add(new Node(key));
        return _nodes.Count - 1;
    }

    private sealed class Node(long key)
    {
        public long Key { get; set; } = key;
        public int Left { get; set; } = -1;
        public int Right { get; set; } = -1;
    }
}
