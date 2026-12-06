package algorithms.interview;

import java.util.HashMap;
import java.util.Map;

/**
 * Least-recently-used cache, O(1) average per operation: a doubly linked list (with a sentinel) from the most to the
 * least recently used entry, and a hash map from each key to its node. Null keys and values are not supported.
 * ({@code java.util.LinkedHashMap} with access order and {@code removeEldestEntry} gives the same behaviour.)
 */
public final class LruCache<K, V> {

    private static final class Node<K, V> {
        K key;
        V value;
        Node<K, V> prev;
        Node<K, V> next;

        Node(K key, V value) {
            this.key = key;
            this.value = value;
        }
    }

    private final int capacity;
    private final Map<K, Node<K, V>> index = new HashMap<>();
    private final Node<K, V> head = new Node<>(null, null); // head.next is the most recent, head.prev the least

    public LruCache(int capacity) {
        this.capacity = capacity;
        head.next = head;
        head.prev = head;
    }

    public int size() {
        return index.size();
    }

    /** The value for key (marking it as most recently used), or null. */
    public V get(K key) {
        Node<K, V> node = index.get(key);
        if (node == null) return null;
        unlink(node);
        linkFirst(node);
        return node.value;
    }

    /** Inserts or updates key; a new key that does not fit evicts the least recently used entry. */
    public void put(K key, V value) {
        if (capacity == 0) return;
        Node<K, V> node = index.get(key);
        if (node != null) {
            node.value = value;
            unlink(node);
            linkFirst(node);
            return;
        }
        if (index.size() == capacity) {
            Node<K, V> last = head.prev;
            unlink(last);
            index.remove(last.key);
        }
        node = new Node<>(key, value);
        linkFirst(node);
        index.put(key, node);
    }

    private void unlink(Node<K, V> node) {
        node.prev.next = node.next;
        node.next.prev = node.prev;
    }

    private void linkFirst(Node<K, V> node) {
        node.next = head.next;
        node.prev = head;
        head.next.prev = node;
        head.next = node;
    }
}
