# Minimal FP-growth implementation (toy, for learning). For large datasets use optimized libs.
from collections import defaultdict, Counter

class FPNode:
    def __init__(self, item, count, parent):
        self.item = item; self.count = count; self.parent = parent
        self.children = {}
        self.link = None

def build_fp_tree(transactions, min_support):
    header = {}
    # count items
    item_counts = Counter()
    for t in transactions:
        for item in t:
            item_counts[item] += 1
    # remove infrequent
    freq_items = {it for it,c in item_counts.items() if c >= min_support}
    if not freq_items: return None, None
    # order items by frequency
    order = {it:i for i,(it,_) in enumerate(item_counts.most_common())}
    root = FPNode(None, 1, None)
    for t in transactions:
        items = [i for i in sorted(t, key=lambda x: order.get(x,0)) if i in freq_items]
        cur = root
        for it in items:
            if it in cur.children:
                cur.children[it].count += 1
            else:
                node = FPNode(it,1,cur)
                cur.children[it] = node
                # update header
                if it in header:
                    last = header[it]
                    while last.link: last = last.link
                    last.link = node
                else:
                    header[it] = node
            cur = cur.children[it]
    return root, header

def mine_tree(header, min_support, prefix, freq_patterns):
    # header items in increasing support order
    items = sorted(header.items(), key=lambda x: x[1].count)
    for item, node in items:
        new_pattern = prefix.copy()
        new_pattern.add(item)
        # compute support
        support = 0
        n = node
        while n:
            support += n.count
            n = n.link
        freq_patterns[frozenset(new_pattern)] = support
        # build conditional pattern base
        conditional = []
        n = node
        while n:
            path = []
            parent = n.parent
            while parent and parent.item is not None:
                path.append(parent.item)
                parent = parent.parent
            for _ in range(n.count):
                if path:
                    conditional.append(path)
            n = n.link
        # build conditional tree
        tree, hdr = build_fp_tree(conditional, min_support)
        if hdr:
            mine_tree(hdr, min_support, new_pattern, freq_patterns)

if __name__ == "__main__":
    transactions = [
        ["milk","bread"],
        ["milk","diaper","beer","eggs"],
        ["milk","diaper","beer","cola"],
        ["bread","milk","diaper","beer"],
        ["bread","milk","diaper","cola"],
    ]
    min_sup = 2
    root, header = build_fp_tree(transactions, min_sup)
    if not header:
        print("No frequent items with given support")
    else:
        patterns = {}
        mine_tree(header, min_sup, set(), patterns)
        print("Frequent patterns and supports:")
        for p,s in patterns.items():
            print(set(p), s)
