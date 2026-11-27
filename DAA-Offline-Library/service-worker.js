
const CACHE_NAME = "daa-codevault-v1";

const FILES_TO_CACHE = [
    "./",
    "./index.html",
    "./style.css",
    "./script.js",
    "./manifest.json",

    "./codes/0-1Knapsack.cpp",
    "./codes/binarySearch.cpp",
    "./codes/fractionalKnapsack.cpp",
    "./codes/GraphColoring.cpp",
    "./codes/jobScheduling.cpp",
    "./codes/maxMin.cpp",
    "./codes/Median.cpp",
    "./codes/mergeSort.cpp",
    "./codes/quickSort.cpp",
    "./codes/RabinKarp.cpp",
    "./codes/RandomizedQuickSort.cpp",
    "./codes/strassens.cpp",
    "./codes/StringMatching.cpp",
    "./codes/SumOfSubsets.cpp"
];

self.addEventListener("install", event => {
    event.waitUntil(
        caches.open(CACHE_NAME)
            .then(cache => cache.addAll(FILES_TO_CACHE))
            .then(() => self.skipWaiting())
    );
});

self.addEventListener("activate", event => {
    event.waitUntil(
        caches.keys().then(keys =>
            Promise.all(
                keys
                    .filter(key => key !== CACHE_NAME)
                    .map(key => caches.delete(key))
            )
        ).then(() => self.clients.claim())
    );
});

self.addEventListener("fetch", event => {
    if (event.request.method !== "GET") return;

    const url = new URL(event.request.url);

    if (url.origin !== self.location.origin) return;

    event.respondWith(
        caches.match(event.request).then(cached => {
            if (cached) return cached;

            return fetch(event.request);
        })
    );
});
