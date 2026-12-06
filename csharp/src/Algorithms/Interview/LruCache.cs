using System.Diagnostics.CodeAnalysis;

namespace ProblemSolving.Algorithms.Interview;

/// <summary>
/// Least-recently-used cache, O(1) average per operation: a linked list from the most to the least recently used
/// entry, and a dictionary from each key to its list node.
/// </summary>
public sealed class LruCache<TKey, TValue>(int capacity) where TKey : notnull
{
    private readonly LinkedList<(TKey Key, TValue Value)> _order = new();
    private readonly Dictionary<TKey, LinkedListNode<(TKey Key, TValue Value)>> _index = new();

    public int Count => _order.Count;

    /// <summary>Looks up key and marks it as the most recently used entry.</summary>
    public bool TryGet(TKey key, [MaybeNullWhen(false)] out TValue value)
    {
        if (!_index.TryGetValue(key, out var node))
        {
            value = default;
            return false;
        }
        MoveToFront(node);
        value = node.Value.Value;
        return true;
    }

    /// <summary>Inserts or updates key; a new key that does not fit evicts the least recently used entry.</summary>
    public void Put(TKey key, TValue value)
    {
        if (capacity == 0) return;
        if (_index.TryGetValue(key, out var node))
        {
            node.Value = (key, value);
            MoveToFront(node);
            return;
        }
        if (_order.Count == capacity)
        {
            var last = _order.Last!;
            _index.Remove(last.Value.Key);
            _order.RemoveLast();
        }
        _index[key] = _order.AddFirst((key, value));
    }

    private void MoveToFront(LinkedListNode<(TKey Key, TValue Value)> node)
    {
        if (node == _order.First) return;
        _order.Remove(node);
        _order.AddFirst(node);
    }
}
