rasterizer: $(wildcard source/*.cpp)
	g++ -O3 -std=c++17 $^ -o $@

clean:
	rm -f rasterizer