"""Local distributed sensor aggregation demo.
Run two workers: python sensor_cluster.py worker --port 8001
                 python sensor_cluster.py worker --port 8002
Then: python sensor_cluster.py client
"""
import argparse
import json
from concurrent.futures import ThreadPoolExecutor
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.request import Request, urlopen


class Worker(BaseHTTPRequestHandler):
    def do_POST(self):
        try:
            length = int(self.headers.get("Content-Length", "0"))
            if not 0 < length <= 10000:
                raise ValueError("Invalid input length")
            values = json.loads(self.rfile.read(length))["values"]
            if not isinstance(values, list) or not values or not all(
                type(v) in (int, float) for v in values
            ):
                raise ValueError("Expected a nonempty list of numbers")
            result = {"sum": sum(values), "count": len(values)}
            body = json.dumps(result).encode()
            self.send_response(200)
        except (ValueError, KeyError, TypeError):
            body = b'{"error":"Invalid input"}'
            self.send_response(400)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)


def aggregate(port, values):
    request = Request(
        f"http://127.0.0.1:{port}/aggregate",
        data=json.dumps({"values": values}).encode(),
        headers={"Content-Type": "application/json"},
        method="POST",
    )
    with urlopen(request, timeout=5) as response:
        return json.load(response)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("role", choices=["worker", "client"])
    parser.add_argument("--port", type=int, default=8001)
    args = parser.parse_args()
    if args.role == "worker":
        with ThreadingHTTPServer(("127.0.0.1", args.port), Worker) as server:
            print(f"Worker listening on localhost:{args.port}", flush=True)
            server.serve_forever()
    else:
        jobs = [(8001, [21.5, 22.0, 22.5]), (8002, [23.0, 24.0])]
        with ThreadPoolExecutor(max_workers=2) as pool:
            results = list(pool.map(lambda job: aggregate(*job), jobs))
        count = sum(r["count"] for r in results)
        print(f"Global average: {sum(r['sum'] for r in results) / count:.2f} C")


if __name__ == "__main__":
    main()
