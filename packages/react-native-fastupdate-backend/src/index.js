import { Hono } from "hono";

const app = new Hono();

app.get("/health", (c) => {
  return c.json({ ok: true });
});

app.get("/updates/check", (c) => {
  const origin = new URL(c.req.url).origin;
  const bundle = "console.log('react-native-fastupdate test bundle');\n";

  return c.json({
    downloadUrl:
      "https://cn.bing.com/th?id=OHR.Qinghai_EN-US8807254633_UHD.jpg&rf=LaDigue_UHD.jpg&pid=hp&w=3840&h=2160&rs=1&c=4", // `${origin}/updates/app.bundle`,
    downloadSize: new TextEncoder().encode(bundle).byteLength,
    version: "0.0.1",
    force: false,
  });
});

app.get("/updates/app.bundle", (c) => {
  return c.text("console.log('react-native-fastupdate test bundle');\n");
});

export default app;
