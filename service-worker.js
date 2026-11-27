
const CACHE_NAME = "daa-codevault-v2";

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
  "./codes/strassenss.cpp",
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
    caches.keys()
      .then(keys =>
        Promise.all(
          keys
            .filter(key => key !== CACHE_NAME)
            .map(key => caches.delete(key))
        )
      )
      .then(() => self.clients.claim())
  );
});

self.addEventListener("fetch", event => {
  if (event.request.method !== "GET") return;

  event.respondWith(
    (async () => {
      const cachedResponse = await caches.match(
        event.request,
        { ignoreSearch: true }
      );

      if (cachedResponse) {
        return cachedResponse;
      }

      if (event.request.mode === "navigate") {
        const offlinePage = await caches.match("./index.html");
        if (offlinePage) return offlinePage;
      }

      try {
        return await fetch(event.request);
      } catch (error) {
        return new Response("File unavailable offline.", {
          status: 503,
          headers: { "Content-Type": "text/plain" }
        });
      }
    })()
  );
});
