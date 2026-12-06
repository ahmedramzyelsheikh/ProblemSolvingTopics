using ProblemSolving.Algorithms.Interview;

namespace ProblemSolving.Algorithms.Tests.Interview;

public class CachesTests
{
    /// <summary>Brute-force cache: a list of entries with use counts and last-use times; eviction scans them all.</summary>
    private sealed class BruteCache(int capacity, bool lfu)
    {
        private sealed class Entry
        {
            public int Key;
            public int Value;
            public long Frequency;
            public long LastUse;
        }

        private readonly List<Entry> _entries = [];
        private long _clock;

        public int Count => _entries.Count;

        public int? Get(int key)
        {
            var entry = _entries.Find(e => e.Key == key);
            if (entry is null) return null;
            entry.Frequency++;
            entry.LastUse = ++_clock;
            return entry.Value;
        }

        public void Put(int key, int value)
        {
            if (capacity == 0) return;
            var entry = _entries.Find(e => e.Key == key);
            if (entry is not null)
            {
                entry.Value = value;
                entry.Frequency++;
                entry.LastUse = ++_clock;
                return;
            }
            if (_entries.Count == capacity)
            {
                var victim = lfu
                    ? _entries.OrderBy(e => e.Frequency).ThenBy(e => e.LastUse).First()
                    : _entries.OrderBy(e => e.LastUse).First();
                _entries.Remove(victim);
            }
            _entries.Add(new Entry { Key = key, Value = value, Frequency = 1, LastUse = ++_clock });
        }
    }

    private static int? Get(LruCache<int, int> cache, int key) => cache.TryGet(key, out var v) ? v : null;

    private static int? Get(LfuCache<int, int> cache, int key) => cache.TryGet(key, out var v) ? v : null;

    [Fact]
    public void LruLeetCodeExample()
    {
        var cache = new LruCache<int, int>(2);
        cache.Put(1, 1);
        cache.Put(2, 2);
        Assert.Equal(1, Get(cache, 1));
        cache.Put(3, 3);
        Assert.Null(Get(cache, 2));
        cache.Put(4, 4);
        Assert.Null(Get(cache, 1));
        Assert.Equal(3, Get(cache, 3));
        Assert.Equal(4, Get(cache, 4));
    }

    [Fact]
    public void LruUpdateRefreshesAndZeroCapacityStoresNothing()
    {
        var cache = new LruCache<int, int>(2);
        cache.Put(1, 1);
        cache.Put(2, 2);
        cache.Put(1, 10);
        cache.Put(3, 3);
        Assert.Equal(10, Get(cache, 1));
        Assert.Null(Get(cache, 2));
        Assert.Equal(2, cache.Count);

        var empty = new LruCache<int, int>(0);
        empty.Put(1, 1);
        Assert.Null(Get(empty, 1));
        Assert.Equal(0, empty.Count);
    }

    [Fact]
    public void LfuLeetCodeExample()
    {
        var cache = new LfuCache<int, int>(2);
        cache.Put(1, 1);
        cache.Put(2, 2);
        Assert.Equal(1, Get(cache, 1));
        cache.Put(3, 3);
        Assert.Null(Get(cache, 2));
        Assert.Equal(3, Get(cache, 3));
        cache.Put(4, 4);
        Assert.Null(Get(cache, 1));
        Assert.Equal(3, Get(cache, 3));
        Assert.Equal(4, Get(cache, 4));
        Assert.Equal(3, cache.Frequency(3));
        Assert.Equal(2, cache.Frequency(4));
    }

    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void MatchesBruteForce(bool lfu)
    {
        for (var seed = 1; seed <= 5; seed++)
        {
            var rng = new Random(seed);
            for (var round = 0; round < 200; round++)
            {
                var capacity = rng.Next(6);
                var lru = new LruCache<int, int>(capacity);
                var lfuCache = new LfuCache<int, int>(capacity);
                var brute = new BruteCache(capacity, lfu);
                var keys = 1 + rng.Next(10);
                for (var step = 0; step < 300; step++)
                {
                    var key = rng.Next(keys);
                    if (rng.Next(2) == 0)
                    {
                        Assert.Equal(brute.Get(key), lfu ? Get(lfuCache, key) : Get(lru, key));
                    }
                    else
                    {
                        var value = rng.Next(1000);
                        if (lfu) lfuCache.Put(key, value);
                        else lru.Put(key, value);
                        brute.Put(key, value);
                    }
                    Assert.Equal(brute.Count, lfu ? lfuCache.Count : lru.Count);
                }
            }
        }
    }
}
