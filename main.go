package main

import "fmt"

func main() {
	fmt.Println("Hello, World!")
}

type PaymentProvider interface {
}

type Razorpay struct {
	amount float64
	id     int
}
