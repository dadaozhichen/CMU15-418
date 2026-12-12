## 实验报告
### program1(负载均衡):
#### hint: 
对比每一个线程的实际花费时间：
```text
time 0.086789 from thread 0
time 0.347595 from thread 1
time 0.348512 from thread 2
time 0.087660 from thread 3
```
发现中间区域花费时间长，需要迭代次数多。
### solution:
按照行循环分配给线程，
```text
1 th1
2 th2
3 th3
4 th1
5 ...

```
