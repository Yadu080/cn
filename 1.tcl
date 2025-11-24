# Create a new Simulator instance
set ns [new Simulator]

# Open files to store NAM and trace output
set nf [open prog1.nam w]
$ns namtrace-all $nf

set nd [open prog1.tr w]
$ns trace-all $nd

# Define a procedure to end the simulation and close the trace files
proc finish {} {
    global ns nf nd     ;# <-- FIXED: nf and nd must be global
    $ns flush-trace
    close $nf
    close $nd
    exec nam prog1.nam &
    exit 0
}

# Create network nodes
set n0 [$ns node]
set n1 [$ns node]
set n2 [$ns node]

# Create duplex links
$ns duplex-link $n0 $n1 1Mb 10ms DropTail
$ns duplex-link $n1 $n2 512Kb 10ms DropTail

# Set queue limit
$ns queue-limit $n1 $n2 10

# Attach UDP & CBR
set udp0 [new Agent/UDP]
$ns attach-agent $n0 $udp0

set cbr0 [new Application/Traffic/CBR]
$cbr0 set packetSize 500
$cbr0 set interval 0.005
$cbr0 attach-agent $udp0

# Sink
set sink [new Agent/Null]
$ns attach-agent $n2 $sink

$ns connect $udp0 $sink

# Events
$ns at 0.2 "$cbr0 start"
$ns at 4.5 "$cbr0 stop"
$ns at 5.0 "finish"

# Run
$ns run
