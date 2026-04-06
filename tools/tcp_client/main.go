package main

import (
	"bufio"
	"fmt"
	"net"
	"os"
	"strings"
	"time"
)

const defaultAddr = "192.168.0.1:8080"

func main() {
	addr := defaultAddr
	if len(os.Args) > 1 {
		addr = os.Args[1]
	}

	fmt.Printf("Arduino TCP 클라이언트\n")
	fmt.Printf("서버 주소: %s\n", addr)
	fmt.Printf("명령어: LED_ON | LED_OFF | quit\n")
	fmt.Println(strings.Repeat("-", 40))

	conn, err := net.DialTimeout("tcp", addr, 5*time.Second)
	if err != nil {
		fmt.Printf("[오류] 연결 실패: %v\n", err)
		os.Exit(1)
	}
	defer conn.Close()
	fmt.Println("[연결됨]")

	// 수신 고루틴
	go func() {
		scanner := bufio.NewScanner(conn)
		for scanner.Scan() {
			fmt.Printf("\r[수신] %s\n> ", scanner.Text())
		}
		fmt.Println("\n[서버 연결 끊김]")
		os.Exit(0)
	}()

	// 송신 (메인)
	stdin := bufio.NewScanner(os.Stdin)
	for {
		fmt.Print("> ")
		if !stdin.Scan() {
			break
		}
		cmd := strings.TrimSpace(stdin.Text())
		if cmd == "" {
			continue
		}
		if cmd == "quit" || cmd == "exit" {
			break
		}
		_, err := fmt.Fprintf(conn, "%s\n", cmd)
		if err != nil {
			fmt.Printf("[오류] 전송 실패: %v\n", err)
			break
		}
	}
}
