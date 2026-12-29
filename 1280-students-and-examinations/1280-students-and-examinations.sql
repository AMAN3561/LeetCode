# Write your MySQL query statement below
SELECT s.student_id, s.student_name,
b.subject_name,
COUNT(e.student_id) AS attended_exams
FROM Students AS s
CROSS JOIN Subjects AS b
LEFT JOIN Examinations AS e
ON e.student_id = s.student_id
AND e.subject_name = b.subject_name
GROUP BY s.student_id, s.student_name,
b.subject_name
ORDER BY s.student_id, b.subject_name;