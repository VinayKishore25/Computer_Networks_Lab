import math

def chi_square(observed, expected):
    if len(observed) != len(expected):
        raise ValueError("Lengths must match")
    chi2 = 0.0
    for o, e in zip(observed, expected):
        if e == 0:
            continue
        chi2 += (o - e)**2 / e
    return chi2

if __name__ == "__main__":
    # example: observed category counts, expected proportional counts
    observed = [50, 30, 20]
    total = sum(observed)
    expected = [total * 0.5, total * 0.3, total * 0.2]
    chi2 = chi_square(observed, expected)
    print("Observed:", observed)
    print("Expected:", [round(e,2) for e in expected])
    print("Chi-square:", chi2)
    # simple interpretation:
    print("Observation: larger chi-square indicates greater deviation from expected distribution.")
