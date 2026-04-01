all:
	clang main.c ball.c paddle.c brick.c game.c background.c effects.c -o breakout -I/opt/homebrew/include -L/opt/homebrew/lib -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo -lm

clean:
	rm -f breakout