import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import test from "node:test";
import { tokenizeCpp } from "./highlight.js";

test("highlighting preserves every character of the published day sources", () => {
  for (const day of ["day00", "day01", "day02"]) {
    const source = readFileSync(new URL(`../src/days/${day}.cpp`, import.meta.url), "utf8");
    assert.equal(tokenizeCpp(source).map(({ text }) => text).join(""), source);
  }
});

test("comments, strings, raw strings, and numbers stay separate from code", () => {
  const source = `#include <vector>\nconst char* text = R"tag(// if "hello")tag";\nchar c = '\\''; // return 42\n/* multi\nline */ int count = 1'000;\n`;
  const tokens = tokenizeCpp(source);
  assert.equal(tokens.map(({ text }) => text).join(""), source);
  assert.ok(tokens.some(({ kind, text }) => kind === "preprocessor" && text === "#include <vector>"));
  assert.ok(tokens.some(({ kind, text }) => kind === "string" && text === 'R"tag(// if "hello")tag"'));
  assert.ok(tokens.some(({ kind, text }) => kind === "string" && text === "'\\''"));
  assert.ok(tokens.some(({ kind, text }) => kind === "comment" && text === "// return 42"));
  assert.ok(tokens.some(({ kind, text }) => kind === "comment" && text === "/* multi\nline */"));
  assert.ok(tokens.some(({ kind, text }) => kind === "number" && text === "1'000"));
  assert.ok(!tokens.some(({ kind, text }) => kind === "keyword" && /if|return/.test(text)));
});

test("preprocessor highlighting applies only at the start of a logical line", () => {
  const source = "  #define VALUE 1 \\\n    + 2\nint x = 3 # 4;\n";
  const tokens = tokenizeCpp(source);
  assert.equal(tokens.map(({ text }) => text).join(""), source);
  assert.equal(tokens.filter(({ kind }) => kind === "preprocessor").length, 1);
  assert.equal(tokens.find(({ kind }) => kind === "preprocessor").text, "#define VALUE 1 \\\n    + 2");
});
