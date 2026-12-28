import { createServer } from "node:http";
import { readFile } from "node:fs/promises";
const allowed = [
  "index.html",
  "style.css",
  "app.mjs",
  "engine.mjs",
  "course.mjs",
  "guide.mjs",
  "guide-model.mjs",
  "guide.css",
];
const mime = {
  html: "text/html",
  css: "text/css",
  mjs: "text/javascript",
  c: "text/plain",
};
createServer(async (req, res) => {
  const path = req.url.split("?")[0];
  const file = path === "/" ? "index.html" : path.slice(1);
  let url;
  if (allowed.includes(file)) url = new URL(file, import.meta.url);
  if (
    /^os_concepts\/scheduling\/cpu_scheduling\/(cpu|priority)_scheduling\.c$/.test(
      file,
    )
  )
    url = new URL("../" + file, import.meta.url);
  if (!url) {
    res.writeHead(404).end();
    return;
  }
  try {
    const body = await readFile(url);
    res.setHeader(
      "Content-Type",
      mime[file.split(".").pop()] + "; charset=utf-8",
    );
    res.setHeader("Cache-Control", "no-store");
    res.end(body);
  } catch {
    res.writeHead(404).end();
  }
}).listen(5173, "127.0.0.1", () =>
  console.log("SystemsLab at http://127.0.0.1:5173/"),
);
