const keywords = new Set([
  "alignas", "alignof", "and", "and_eq", "asm", "bitand", "bitor", "break", "case",
  "catch", "class", "compl", "concept", "const", "consteval", "constexpr", "constinit",
  "const_cast", "continue", "co_await", "co_return", "co_yield", "decltype", "default",
  "delete", "do", "dynamic_cast", "else", "enum", "explicit", "export", "extern",
  "final", "for", "friend", "goto", "if", "inline", "mutable", "namespace", "new",
  "noexcept", "not", "not_eq", "operator", "or", "or_eq", "override", "private",
  "protected", "public", "register", "reinterpret_cast", "requires", "return", "sizeof",
  "static", "static_assert", "static_cast", "struct", "switch", "template", "this",
  "thread_local", "throw", "try", "typedef", "typeid", "typename", "union", "using",
  "virtual", "volatile", "while", "xor", "xor_eq",
]);

const types = new Set([
  "auto", "bool", "char", "char8_t", "char16_t", "char32_t", "double", "float", "int",
  "long", "short", "signed", "unsigned", "void", "wchar_t",
]);

const literals = new Set(["false", "nullptr", "true"]);
const identifier = /[A-Za-z_][A-Za-z_0-9]*/y;
const number = /(?:0[xX](?:[\da-fA-F']+(?:\.[\da-fA-F']*)?|\.[\da-fA-F']+)(?:[pP][+-]?[\d']+)?|0[bB][01']+|(?:\d[\d']*(?:\.[\d']*)?|\.[\d']+)(?:[eE][+-]?[\d']+)?)(?:[uUlLfFzZ]+|_[A-Za-z_]\w*)?/y;
const rawString = /(?:u8|[uUL])?R"([^ ()\\\t\r\n]{0,16})\(/y;
const call = /[ \t]*\(/y;

export function tokenizeCpp(source) {
  const tokens = [];
  let index = 0;
  let plainStart = 0;
  let onlyWhitespaceOnLine = true;

  function updateLineState(end) {
    const chunk = source.slice(index, end);
    const newline = chunk.lastIndexOf("\n");
    if (newline !== -1) {
      onlyWhitespaceOnLine = /^[ \t\r]*$/.test(chunk.slice(newline + 1));
    } else if (/[^ \t\r]/.test(chunk)) {
      onlyWhitespaceOnLine = false;
    }
    index = end;
  }

  function take(kind, end) {
    if (plainStart < index) tokens.push({ kind: "plain", text: source.slice(plainStart, index) });
    tokens.push({ kind, text: source.slice(index, end) });
    updateLineState(end);
    plainStart = end;
  }

  while (index < source.length) {
    const char = source[index];
    const next = source[index + 1];

    if (char === "#" && onlyWhitespaceOnLine) {
      let end = index + 1;
      while (end < source.length) {
        if (source[end] === "\\" && source[end + 1] === "\n") end += 2;
        else if (source[end] === "\n") break;
        else end += 1;
      }
      take("preprocessor", end);
    } else if (char === "/" && next === "/") {
      const newline = source.indexOf("\n", index + 2);
      take("comment", newline === -1 ? source.length : newline);
    } else if (char === "/" && next === "*") {
      const close = source.indexOf("*/", index + 2);
      take("comment", close === -1 ? source.length : close + 2);
    } else {
      rawString.lastIndex = index;
      const raw = rawString.exec(source);
      if (raw && (index === 0 || !/[A-Za-z_0-9]/.test(source[index - 1]))) {
        const close = source.indexOf(`)${raw[1]}"`, rawString.lastIndex);
        take("string", close === -1 ? source.length : close + raw[1].length + 2);
      } else if (char === '"' || char === "'") {
        let end = index + 1;
        while (end < source.length) {
          if (source[end] === "\\" && end + 1 < source.length) end += 2;
          else if (source[end] === char) { end += 1; break; }
          else if (source[end] === "\n") break;
          else end += 1;
        }
        take("string", end);
      } else if ((char >= "0" && char <= "9") || (char === "." && next >= "0" && next <= "9")) {
        number.lastIndex = index;
        const match = number.exec(source);
        if (match && (index === 0 || !/[A-Za-z_0-9]/.test(source[index - 1]))) {
          take("number", number.lastIndex);
        } else {
          updateLineState(index + 1);
        }
      } else if (/[A-Za-z_]/.test(char)) {
        identifier.lastIndex = index;
        const word = identifier.exec(source)[0];
        const end = identifier.lastIndex;
        let kind = null;
        if (keywords.has(word)) kind = "keyword";
        else if (types.has(word)) kind = "type";
        else if (literals.has(word)) kind = "number";
        else {
          call.lastIndex = end;
          if (call.exec(source)) kind = "function";
        }
        if (kind) take(kind, end);
        else updateLineState(end);
      } else {
        updateLineState(index + 1);
      }
    }
  }

  if (plainStart < source.length) tokens.push({ kind: "plain", text: source.slice(plainStart) });
  return tokens;
}

export function highlightCpp(source, codeElement) {
  const fragment = document.createDocumentFragment();
  for (const { kind, text } of tokenizeCpp(source)) {
    if (kind === "plain") {
      fragment.append(document.createTextNode(text));
    } else {
      const span = document.createElement("span");
      span.className = `token-${kind}`;
      span.textContent = text;
      fragment.append(span);
    }
  }
  codeElement.replaceChildren(fragment);
}
