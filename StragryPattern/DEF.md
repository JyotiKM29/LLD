
# Strategy Pattern :
Strategy Pattern is a behavioural design pattern that we use when we have multiple ways of performing the same operation.

Instead of keeping all these implementations inside a single class, we encapsulate each algorithm into a separate class and make them implement a common interface.

This allows us to interchange these algorithms at runtime without modifying the core business logic.

For example, in a payment system, we can have different payment methods such as UPI, credit cards and wallets. All of them perform the same operation, which is payment, but their internal implementations are different.

So, I can define a common PaymentStrategy interface and create separate concrete strategies for each payment method.

This improves extensibility, maintainability and separation of concerns. It also helps us follow the Open/Closed Principle, Single Responsibility Principle and Dependency Inversion Principle.

However, if we have only one implementation and don't expect the behaviour to vary, introducing the Strategy Pattern may add unnecessary complexity.