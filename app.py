from http.server import HTTPServer, BaseHTTPRequestHandler

class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        self.send_response(200)
        self.send_header("Content-type", "text/plain")
        self.end_headers()
        message = "Hello from inside the isolated container!\n"
        self.wfile.write(message.encode())

server = HTTPServer(("0.0.0.0", 8080), Handler)
print("Serving on port 8080...")
server.serve_forever()
