const assetVersion = new URL(import.meta.url).search;

function assetUrl(path) {
  const url = new URL(path, import.meta.url);
  url.search = assetVersion;
  return url;
}

const runnerPromise = import(assetUrl("./aoc2026.js").href).then(({ default: createAoCRunner }) =>
  createAoCRunner({ locateFile: (file) => assetUrl(file).href }),
);

runnerPromise.then(
  () => self.postMessage({ type: "ready" }),
  (error) => self.postMessage({ type: "fatal", error: String(error) }),
);

self.onmessage = async ({ data }) => {
  if (data.type !== "run") return;
  try {
    const runner = await runnerPromise;
    const response = runner.ccall("aoc_run", "string", ["string", "string"], [data.day, data.input]);
    self.postMessage({ type: "result", requestId: data.requestId, result: JSON.parse(response) });
  } catch (error) {
    self.postMessage({ type: "result", requestId: data.requestId, result: { error: String(error) } });
  }
};
