const elements = {
  dayList: document.querySelector("#day-list"),
  progressCount: document.querySelector("#progress-count"),
  progressFill: document.querySelector("#progress-fill"),
  runnerTitle: document.querySelector("#runner-title"),
  runnerDescription: document.querySelector("#runner-description"),
  engineStatus: document.querySelector("#engine-status"),
  input: document.querySelector("#puzzle-input"),
  inputFile: document.querySelector("#input-file"),
  clearInput: document.querySelector("#clear-input"),
  runButton: document.querySelector("#run-button"),
  partOne: document.querySelector("#part-one"),
  partTwo: document.querySelector("#part-two"),
  partOneTime: document.querySelector("#part-one-time"),
  partTwoTime: document.querySelector("#part-two-time"),
  partOneVariants: document.querySelector("#part-one-variants"),
  partTwoVariants: document.querySelector("#part-two-variants"),
  runMessage: document.querySelector("#run-message"),
  sourceCode: document.querySelector("#source-code"),
  sourceFilename: document.querySelector("#source-filename"),
  sourceMessage: document.querySelector("#source-message"),
  copySource: document.querySelector("#copy-source"),
  downloadSource: document.querySelector("#download-source"),
};

const assetVersion = new URL(import.meta.url).search;
const drafts = new Map();
const samples = new Map();
let days = [];
let totalDays = 12;
let selectedDay = null;
let sourceText = "";
let worker = null;
let engineReady = false;
let running = false;
let requestId = 0;

function assetUrl(path) {
  const url = new URL(path, import.meta.url);
  url.search = assetVersion;
  return url;
}

const highlighter = import(assetUrl("./highlight.js")).catch(() => null);

function labelFor(id) {
  return id === "day00" ? "Starter demo" : `Day ${id.slice(3)}`;
}

function setEngineStatus(message, state = "loading") {
  elements.engineStatus.textContent = message;
  elements.engineStatus.dataset.state = state;
}

function resetResults(message = "Run the solution to see its answers.") {
  elements.partOne.textContent = "—";
  elements.partTwo.textContent = "—";
  elements.partOneTime.textContent = "";
  elements.partTwoTime.textContent = "";
  elements.partOneVariants.replaceChildren();
  elements.partTwoVariants.replaceChildren();
  elements.runMessage.textContent = message;
  elements.runMessage.dataset.state = "idle";
}

function formatSolveTime(milliseconds) {
  if (milliseconds <= 0) return "below timer resolution";
  if (milliseconds < 1) return `${(milliseconds * 1000).toPrecision(3)} µs`;
  return `${milliseconds.toFixed(3)} ms`;
}

function solveTimeLabel(milliseconds, runs = 1) {
  const label = runs > 1 ? `Average solve time (${runs.toLocaleString()} runs)` : "Solve time";
  return `${label}: ${formatSolveTime(milliseconds)}`;
}

function renderVariants(variants) {
  for (const variant of variants) {
    const card = document.createElement("div");
    card.className = "result-card";
    const name = document.createElement("span");
    name.textContent = variant.name;
    const answer = document.createElement("output");
    answer.textContent = variant.answer;
    const time = document.createElement("small");
    time.className = "solve-time";
    time.textContent = solveTimeLabel(variant.ms, variant.runs);
    card.append(name, answer, time);
    (variant.part === 1 ? elements.partOneVariants : elements.partTwoVariants).append(card);
  }
}

function startWorker() {
  worker?.terminate();
  engineReady = false;
  elements.runButton.disabled = true;
  setEngineStatus("Loading WebAssembly…");
  worker = new Worker(assetUrl("./worker.js"), { type: "module" });
  worker.onmessage = ({ data }) => {
    if (data.type === "ready") {
      engineReady = true;
      elements.runButton.disabled = false;
      setEngineStatus("WebAssembly ready", "ready");
    } else if (data.type === "fatal") {
      setEngineStatus("WebAssembly failed", "error");
      elements.runMessage.textContent = `Could not load the C++ module: ${data.error}`;
      elements.runMessage.dataset.state = "error";
    } else if (data.type === "result" && data.requestId === requestId) {
      running = false;
      elements.runButton.disabled = false;
      elements.runButton.textContent = "Run solution";
      if (data.result.error) {
        resetResults(data.result.error);
        elements.runMessage.dataset.state = "error";
      } else {
        elements.partOne.textContent = data.result.part1;
        elements.partTwo.textContent = data.result.part2;
        elements.partOneTime.textContent = solveTimeLabel(data.result.part1Ms, data.result.part1Runs);
        elements.partTwoTime.textContent = solveTimeLabel(data.result.part2Ms, data.result.part2Runs);
        renderVariants(data.result.variants ?? []);
        elements.runMessage.textContent = "Completed in your browser.";
        elements.runMessage.dataset.state = "success";
      }
    }
  };
  worker.onerror = () => {
    running = false;
    engineReady = false;
    elements.runButton.disabled = true;
    elements.runButton.textContent = "Run solution";
    setEngineStatus("WebAssembly failed", "error");
    elements.runMessage.textContent = "Could not start the WebAssembly worker. Serve the Hugo site over HTTP(S).";
    elements.runMessage.dataset.state = "error";
  };
}

function renderDays() {
  const available = new Set(days.map(({ id }) => id));
  const solved = days.filter(({ id }) => id !== "day00").length;
  elements.progressCount.innerHTML = `${solved} <span>/ ${totalDays}</span>`;
  elements.progressFill.style.width = `${(solved / totalDays) * 100}%`;

  const demo = document.createElement("button");
  demo.type = "button";
  demo.className = "demo-day";
  demo.textContent = "Starter demo";
  demo.disabled = !available.has("day00");
  demo.dataset.day = "day00";
  demo.addEventListener("click", () => selectDay("day00"));
  elements.dayList.append(demo);

  const grid = document.createElement("div");
  grid.className = "day-grid";
  for (let number = 1; number <= totalDays; number += 1) {
    const id = `day${String(number).padStart(2, "0")}`;
    const tile = document.createElement("button");
    tile.type = "button";
    tile.className = "day-tile";
    tile.textContent = String(number).padStart(2, "0");
    tile.title = available.has(id) ? labelFor(id) : `${labelFor(id)}: no solution yet`;
    tile.setAttribute("aria-label", tile.title);
    tile.disabled = !available.has(id);
    tile.dataset.day = id;
    tile.addEventListener("click", () => selectDay(id));
    grid.append(tile);
  }
  elements.dayList.append(grid);
}

async function selectDay(id) {
  const day = days.find((entry) => entry.id === id);
  if (!day) return;

  if (running) {
    requestId += 1;
    running = false;
    elements.runButton.textContent = "Run solution";
    startWorker();
  }
  if (selectedDay) drafts.set(selectedDay.id, elements.input.value);
  selectedDay = day;
  document.querySelectorAll("[data-day]").forEach((button) => {
    const active = button.dataset.day === id;
    button.classList.toggle("is-active", active);
    if (active) button.setAttribute("aria-current", "true");
    else button.removeAttribute("aria-current");
  });
  elements.runnerTitle.textContent = labelFor(id);
  elements.runnerDescription.textContent = id === "day00"
    ? "A setup check: part one counts nonempty lines and part two sums their integers. This is not an Advent of Code answer."
    : "Paste your puzzle input below and run the compiled C++ solution.";
  elements.input.value = drafts.get(id) ?? samples.get(id) ?? "";
  elements.sourceFilename.textContent = `${id}.cpp`;
  elements.downloadSource.href = assetUrl(day.source).href;
  elements.downloadSource.download = `${id}.cpp`;
  elements.sourceCode.textContent = "Loading source…";
  elements.sourceMessage.textContent = "";
  sourceText = "";
  resetResults();
  const url = new URL(location.href);
  url.searchParams.set("day", id);
  history.replaceState(null, "", url);

  try {
    const response = await fetch(assetUrl(day.source));
    if (!response.ok) throw new Error(`HTTP ${response.status}`);
    const code = await response.text();
    if (selectedDay.id !== id) return;
    sourceText = code;
    const module = await highlighter;
    if (selectedDay.id !== id) return;
    if (module) module.highlightCpp(code, elements.sourceCode);
    else {
      elements.sourceCode.textContent = code;
      elements.sourceMessage.textContent = "Highlighting unavailable; showing plain source.";
    }
  } catch (error) {
    if (selectedDay.id !== id) return;
    elements.sourceCode.textContent = "Source unavailable.";
    elements.sourceMessage.textContent = `Could not load ${id}.cpp: ${error}`;
  }
}

function runSolution() {
  if (!selectedDay || !engineReady || running) return;
  running = true;
  requestId += 1;
  elements.runButton.disabled = true;
  elements.runButton.textContent = "Running…";
  resetResults("Running C++ in WebAssembly…");
  worker.postMessage({ type: "run", requestId, day: selectedDay.id, input: elements.input.value });
}

elements.runButton.addEventListener("click", runSolution);
elements.input.addEventListener("keydown", (event) => {
  if ((event.ctrlKey || event.metaKey) && event.key === "Enter") {
    event.preventDefault();
    runSolution();
  }
});
elements.clearInput.addEventListener("click", () => {
  elements.input.value = "";
  elements.input.focus();
});
elements.inputFile.addEventListener("change", async () => {
  const file = elements.inputFile.files?.[0];
  if (file) elements.input.value = await file.text();
  elements.inputFile.value = "";
});
elements.copySource.addEventListener("click", async () => {
  if (!sourceText) return;
  try {
    await navigator.clipboard.writeText(sourceText);
    elements.sourceMessage.textContent = "Source copied.";
  } catch {
    elements.sourceMessage.textContent = "Copy needs HTTPS or localhost. Use Download .cpp instead.";
  }
});

async function initialize() {
  try {
    const response = await fetch(assetUrl("./days.json"));
    if (!response.ok) throw new Error(`HTTP ${response.status}`);
    ({ days, totalDays } = await response.json());
    await Promise.all(days.filter(({ sample }) => sample).map(async (day) => {
      try {
        const sampleResponse = await fetch(assetUrl(day.sample));
        if (sampleResponse.ok) samples.set(day.id, await sampleResponse.text());
      } catch {
        // A missing optional sample leaves the input box empty.
      }
    }));
    renderDays();
    const requestedDay = new URL(location.href).searchParams.get("day");
    await selectDay(days.some(({ id }) => id === requestedDay) ? requestedDay : days.find(({ id }) => id !== "day00")?.id ?? "day00");
    startWorker();
  } catch (error) {
    setEngineStatus("Site files missing", "error");
    elements.runMessage.textContent = `Could not load the solution list: ${error}`;
    elements.runMessage.dataset.state = "error";
  }
}

initialize();
