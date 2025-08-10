# Composable Behavior Pattern

## Intent
The **Composable Behavior Pattern** is a design pattern that enables efficient and flexible composition of behaviors in objects. It is particularly useful when dealing with a large number of decorators, where performance and memory efficiency are critical. This pattern allows developers to override only the necessary methods in decorators, improving code maintainability.

## Motivation
In traditional decorator patterns, each decorator wraps the entire object, leading to increased memory usage and complexity. Additionally, decorators introduce overhead for dispatching method calls to the wrapped object, which can negatively impact performance, especially in scenarios with deep decorator chains. Furthermore, when new methods are added to the interface, all existing decorators must be updated, which can be cumbersome.

The **Composable Behavior Pattern** addresses these issues by:
- Allowing decorators to override only the methods they need.
- Reducing memory overhead by avoiding redundant object wrapping.
- Providing efficient polymorphism without requiring smart pointers or complex memory management.

This pattern is ideal for scenarios where:
- A large number of decorators are required.
- Performance and memory efficiency are critical.
- The interface of the base class evolves over time.

## Applicability
Use the **Composable Behavior Pattern** when:
- You need to dynamically add or modify behaviors of objects at runtime.
- You want to avoid the overhead of traditional decorator patterns.
- You want to ensure that adding new methods to the interface does not require changes to all existing decorators.

## Structure
The **Composable Behavior Pattern** consists of the following components:
1. **Base Class (`Page`)**: Defines the interface and holds a composition of implementations (`Impl`).
2. **Implementation Interfaces (`TitleImpl`, `ContentImpl`, `RenameImpl`)**: Represent specific behaviors that can be overridden by decorators.
3. **Concrete Implementations**: Provide default or customized behavior for specific methods.
4. **Decorators**: Extend the base class and override specific behaviors by replacing the corresponding implementation in the composition.

## Participants
1. **Page**: The base class that provides the interface for behaviors (`content`, `title`, `rename`) and manages the composition of implementations.
2. **Impl**: A container for behavior implementations (`TitleImpl`, `ContentImpl`, `RenameImpl`).
3. **TitleImpl, ContentImpl, RenameImpl**: Abstract interfaces for specific behaviors.
4. **Concrete Implementations**: Provide default or customized behavior for specific methods.
5. **Decorators**: Extend the base class and replace specific implementations in the composition.

## Collaborations
- The `Page` class delegates method calls (`content`, `title`, `rename`) to the corresponding implementations in the `Impl` container.
- Decorators replace specific implementations in the `Impl` container to modify behavior.
- When copying or moving objects, the `copy` methods ensure that the correct implementations are replicated.

## Consequences
### Advantages
1. **Memory Efficiency**: Decorators occupy minimal memory by overriding only the necessary methods.
2. **Simplified Polymorphism**: Efficient polymorphism is achieved by reducing the chain of pointer dereferencing during method calls.
3. **Ease of Maintenance**: Adding new methods to the interface does not require changes to all existing decorators.
4. **Flexibility**: Behaviors can be composed dynamically at runtime.

### Disadvantages
1. **Interface Growth**: The base class interface may grow as more behaviors are added.
2. **Manual Memory Management**: Implementations must handle memory allocation and deallocation explicitly.
3. **Strict Copying Rules**: Copying requires careful adherence to the order of operations in constructors and copy methods.

## Implementation
You can look it up in the source code

## Future Work
### Benchmark Performance Assessment
To further validate the advantages of the **Composable Behavior Pattern**, a benchmark performance assessment will be conducted. This will compare the memory usage, execution time, and scalability of this pattern against traditional decorator patterns. The benchmark will include:
- **Memory Usage**: Measure the memory footprint of objects with multiple decorators.
- **Execution Time**: Evaluate the speed of method calls and object copying.
- **Scalability**: Assess performance as the number of decorators increases.

The results of this benchmark will be published in the repository to provide quantitative evidence of the pattern's efficiency.

### Automation of Code Conversion
The complexity of this pattern can be mitigated by automating the conversion of traditional decorator-based code into the **Composable Behavior Pattern** during precompile time. This automation would eliminate manual implementation of copy methods and memory management, making the pattern more accessible and reducing potential errors.

### Invitation to Contribute
We welcome contributions to this repository! If you are interested in:
- Implementing the benchmark performance assessment.
- Developing tools for automated code conversion.
- Extending the pattern with additional features or use cases.

Feel free to open issues, submit pull requests, or share your ideas. Together, we can refine and expand the **Composable Behavior Pattern** to make it even more powerful and accessible.

---
Make C++ great again!