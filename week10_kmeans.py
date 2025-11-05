import random, math
def kmeans(points, k, maxiter=100):
    centroids = random.sample(points, k)
    for _ in range(maxiter):
        clusters = [[] for _ in range(k)]
        for p in points:
            dists = [math.dist(p, c) for c in centroids]
            clusters[dists.index(min(dists))].append(p)
        new_centroids = []
        for cl in clusters:
            if cl:
                new_centroids.append([sum(x)/len(cl) for x in zip(*cl)])
            else:
                new_centroids.append(random.choice(points))
        if new_centroids == centroids: break
        centroids = new_centroids
    return clusters, centroids

if __name__ == "__main__":
    # sample 2D points
    pts = [(random.uniform(0,10), random.uniform(0,10)) for _ in range(60)]
    clusters, cents = kmeans(pts, 3)
    for i,c in enumerate(clusters):
        print(f"Cluster {i} size: {len(c)} centroid: {cents[i]}")
