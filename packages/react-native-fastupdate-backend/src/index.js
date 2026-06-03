import { Hono } from "hono";

const app = new Hono();

app.get("/health", (c) => {
  return c.json({ ok: true });
});

app.get("/updates/check", (c) => {
  const origin = new URL(c.req.url).origin;

  return c.json({
    downloadUrl: `${origin}/updates/app.bundle`,
    downloadSize: 0,
    version: "0.0.1",
    force: false,
  });
});

export default app;
