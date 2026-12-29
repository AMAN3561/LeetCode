# Write your MySQL query statement below
select name as Customers
from Customers
where not exists(
    select 1
    from Orders
    where Orders.customerId = Customers.id
);