from itertools import combinations, chain
from collections import defaultdict

def apriori(transactions, min_support):
    itemset = set(chain.from_iterable(transactions))
    freq = {}
    L1 = {frozenset([item]) for item in itemset if sum(1 for t in transactions if item in t) >= min_support}
    L = [L1]
    k = 2
    while L[-1]:
        cand = set()
        prev = list(L[-1])
        for i in range(len(prev)):
            for j in range(i+1,len(prev)):
                union = prev[i] | prev[j]
                if len(union) == k:
                    cand.add(union)
        Lk = {c for c in cand if sum(1 for t in transactions if c.issubset(t)) >= min_support}
        L.append(Lk); k +=1
    # flatten frequent itemsets
    freq_sets = set().union(*L)
    return freq_sets

def gen_rules(freq_sets, transactions, min_conf):
    rules = []
    trans_count = len(transactions)
    for itemset in freq_sets:
        if len(itemset) < 2: continue
        for r in map(frozenset, chain.from_iterable(combinations(itemset, i) for i in range(1,len(itemset)))):
            antecedent = r
            consequent = itemset - r
            supp_item = sum(1 for t in transactions if itemset.issubset(t))
            supp_antec = sum(1 for t in transactions if antecedent.issubset(t))
            conf = supp_item / supp_antec if supp_antec else 0
            if conf >= min_conf:
                rules.append((set(antecedent), set(consequent), conf, supp_item/trans_count))
    return rules

if __name__ == "__main__":
    trans = [
        {"milk","bread"},
        {"milk","diaper","beer","eggs"},
        {"milk","diaper","beer","cola"},
        {"bread","milk","diaper","beer"},
        {"bread","milk","diaper","cola"},
    ]
    min_sup = 2
    min_conf = 0.6
    freq = apriori(trans, min_sup)
    print("Frequent itemsets:", freq)
    rules = gen_rules(freq, trans, min_conf)
    print("Association rules (antecedent => consequent, conf, support):")
    for a,c,conf,supp in rules: print(a, "=>", c, f" conf={conf:.2f} supp={supp:.2f}")
