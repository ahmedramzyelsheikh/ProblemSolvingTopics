using System.Diagnostics.CodeAnalysis;

namespace ProblemSolving.Algorithms.Interview;

/// <summary>
/// Least-frequently-used cache, ties broken by least recent use, O(1) average per operation. Every frequency has a
/// bucket (a linked list of its keys, most recent first) and the smallest non-empty frequency is tracked: a use moves
/// the key from bucket f to bucket f + 1, and a new key resets the minimum to 1.
/// </summary>
public sealed class LfuCache<TKey, TValue>(int capacity) where TKey : notnull
{
    private sealed class Entry(TValue value, LinkedListNode<TKey> position)
    {
        public TValue Value { get; set; } = value;
        public long Frequency { get; set; } = 1;
        public LinkedListNode<TKey> Position { get; set; } = position;
    }

    private readonly Dictionary<TKey, Entry> _entries = new();
    private readonly Dictionary<long, LinkedList<TKey>> _buckets = new();
    private long _minFrequency;

    public int Count => _entries.Count;

    /// <summary>The use count of key (0 if absent).</summary>
    public long Frequency(TKey key) => _entries.TryGetValue(key, out var entry) ? entry.Frequency : 0;

    public bool TryGet(TKey key, [MaybeNullWhen(false)] out TValue value)
    {
        if (!_entries.TryGetValue(key, out var entry))
        {
            value = default;
            return false;
        }
        Touch(key, entry);
        value = entry.Value;
        return true;
    }

    /// <summary>
    /// Inserts or updates key (an update counts as a use); a new key that does not fit evicts the least frequently
    /// used entry, the least recently used among those.
    /// </summary>
    public void Put(TKey key, TValue value)
    {
        if (capacity == 0) return;
        if (_entries.TryGetValue(key, out var existing))
        {
            existing.Value = value;
            Touch(key, existing);
            return;
        }
        if (_entries.Count == capacity)
        {
            var victims = _buckets[_minFrequency];
            _entries.Remove(victims.Last!.Value);
            victims.RemoveLast();
            if (victims.Count == 0) _buckets.Remove(_minFrequency);
        }
        _entries[key] = new Entry(value, Bucket(1).AddFirst(key));
        _minFrequency = 1;
    }

    private LinkedList<TKey> Bucket(long frequency)
    {
        if (!_buckets.TryGetValue(frequency, out var bucket))
        {
            bucket = new LinkedList<TKey>();
            _buckets[frequency] = bucket;
        }
        return bucket;
    }

    private void Touch(TKey key, Entry entry)
    {
        var bucket = _buckets[entry.Frequency];
        bucket.Remove(entry.Position);
        if (bucket.Count == 0)
        {
            _buckets.Remove(entry.Frequency);
            if (_minFrequency == entry.Frequency) _minFrequency++;
        }
        entry.Frequency++;
        entry.Position = Bucket(entry.Frequency).AddFirst(key);
    }
}
